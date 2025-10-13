#include "D3D11Renderer.h"
#include <iostream>
#include "SDL3/SDL_system.h"

namespace Nutty 
{

	D3D11Renderer::D3D11Renderer(SDL_Window* wHnd)
	{
		windowHandle = wHnd;
		
		createFactory();
		createDevice();
		createSwapChain();
		createRenderTargetView();
		createDepthBuffer();
		createDepthStencil();
		createDepthStencilView();
		createRasterStates();

		int w;
		int h;

		SDL_GetWindowSize(wHnd, &w, &h);

		//create the viewport and create the matrices
		viewport.Width = (float)w;
		viewport.Height = (float)h;
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		viewport.TopLeftX = 0.0f;
		viewport.TopLeftY = 0.0f;

		context->RSSetViewports(1, &viewport);

		float fieldOfView = (float)DirectX::XM_PI / 4.0f;
		float screenAspect = (float)w / (float)h;

		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, nearPlane, farPlane);

		worldMatrix = DirectX::XMMatrixIdentity();

		orthoMatrix = DirectX::XMMatrixOrthographicLH((float)w, (float)h, nearPlane, farPlane);

		InitShaders();


	}



	D3D11Renderer::~D3D11Renderer()
	{
	

	}

	void D3D11Renderer::beginScene()
	{
		//clears the window with a chosen colour and also clears the depth stencil
		float colour[4];
		//0, 1, 0.925
		colour[0] = 0.f;
		colour[1] = 1.f;
		colour[2] = 0.925f;
		colour[3] = 1.f;

		

		context->ClearRenderTargetView(*target.GetAddressOf(), colour);
		context->ClearDepthStencilView(*depthStencilView.GetAddressOf(), D3D11_CLEAR_DEPTH, 1.0f, 0);


	}

	void D3D11Renderer::endScene()
	{
		//ending presents the final frame to the front buffer (the window)
		swapChain->Present(0, 0);
	}

	void D3D11Renderer::SetWindowDimensions(float x, float y)
	{
		//takes in the new dimesions when the window is resized
		
		viewport.Width = x;
		viewport.Height = y;

		context->RSSetViewports(1, &viewport);
	
		//resize the swap chains buffer to match new client size of the window (just the renderable part of the window)
	
		swapChain->ResizeBuffers(0, x, y, DXGI_FORMAT_UNKNOWN, 0);

		createRenderTargetView();

		std::cout << "WINDOW NEW X : " << x << " | WINDOW NEW Y : " << y << std::endl;

	}

	void D3D11Renderer::createDevice()
	{
		//prefferef feature level
		D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;

		HRESULT hr = S_OK;
		//feature levels we want to check for support of by our hardware
		const D3D_FEATURE_LEVEL featureLevels[] =
		{
			D3D_FEATURE_LEVEL_11_1,
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0,
		};

		//API call to create the device and if fails we print to console
		hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, device.GetAddressOf(), nullptr, context.GetAddressOf());

		if (FAILED(hr))
		{
			std::cout << "FAILED TO CREATE DIRECTX DEVICE" << std::endl;
		}


	}

	void D3D11Renderer::createSwapChain()
	{

		hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(windowHandle), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

		DXGI_SWAP_CHAIN_DESC desc;
		ZeroMemory(&desc, sizeof(desc));
		desc.BufferCount = 1;
		desc.BufferDesc.Width = 640;
		desc.BufferDesc.Height = 480;
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferDesc.RefreshRate.Numerator = 60;
		desc.BufferDesc.RefreshRate.Denominator = 1;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.OutputWindow = hwnd;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Windowed = TRUE;

		HRESULT	hr = factory->CreateSwapChain(*device.GetAddressOf(), &desc, swapChain.GetAddressOf());

		if (FAILED(hr))
		{
			std::cout << "FAILED TO CREATE SWAP CHAIN" << std::endl;
		}

	}

	void D3D11Renderer::createFactory()
	{
		HRESULT hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)factory.GetAddressOf());

		if (FAILED(hr))
		{
			std::cout << "FAILED TO CREATE IDXGI FACTORY" << std::endl;
		}
	}

	void D3D11Renderer::createRenderTargetView()
	{
		ID3D11Texture2D* backBuffer;
		swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBuffer);
		device->CreateRenderTargetView(backBuffer, NULL, target.GetAddressOf());
		backBuffer->Release();

	}


	void D3D11Renderer::createDepthBuffer()
	{
		D3D11_TEXTURE2D_DESC depthDesc;
		ZeroMemory(&depthDesc, sizeof(depthDesc));
		depthDesc.Width = 1920.f;
		depthDesc.Height = 1080.f;
		depthDesc.MipLevels = 1;
		depthDesc.ArraySize = 1;
		depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthDesc.SampleDesc.Count = 1;
		depthDesc.SampleDesc.Quality = 0;
		depthDesc.Usage = D3D11_USAGE_DEFAULT;
		depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		depthDesc.CPUAccessFlags = 0;
		depthDesc.MiscFlags = 0;

		device->CreateTexture2D(&depthDesc, NULL, depthStencilBuffer.GetAddressOf());
		
	}

	void D3D11Renderer::createDepthStencil()
	{
		D3D11_DEPTH_STENCIL_DESC depthStencilDesc;
		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
		depthStencilDesc.DepthEnable = true;
		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
		depthStencilDesc.StencilEnable = true;
		depthStencilDesc.StencilReadMask = 0xFF;
		depthStencilDesc.StencilWriteMask = 0xFF;
		depthStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
		depthStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
		depthStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
		depthStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;


		device->CreateDepthStencilState(&depthStencilDesc, depthStencilState.GetAddressOf());
		context->OMSetDepthStencilState(*depthStencilState.GetAddressOf(), 1);

	}

	void D3D11Renderer::createDepthStencilView()
	{
		D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
		ZeroMemory(&depthStencilViewDesc, sizeof(depthStencilViewDesc));
		depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		depthStencilViewDesc.Texture2D.MipSlice = 0;

		device->CreateDepthStencilView(*depthStencilBuffer.GetAddressOf(), &depthStencilViewDesc, depthStencilView.GetAddressOf());
		context->OMSetRenderTargets(1, target.GetAddressOf(), *depthStencilView.GetAddressOf());


	}

	void D3D11Renderer::createRasterStates()
	{
		D3D11_RASTERIZER_DESC rasterDesc;
		rasterDesc.AntialiasedLineEnable = false;
		rasterDesc.CullMode = D3D11_CULL_BACK;
		rasterDesc.DepthBias = 0;
		rasterDesc.DepthBiasClamp = 0.0f;
		rasterDesc.DepthClipEnable = true;
		rasterDesc.FillMode = D3D11_FILL_SOLID;
		rasterDesc.FrontCounterClockwise = true;
		rasterDesc.MultisampleEnable = false;
		rasterDesc.ScissorEnable = false;
		rasterDesc.SlopeScaledDepthBias = 0.0f;

		device->CreateRasterizerState(&rasterDesc, rasterState.GetAddressOf());
		context->RSSetState(*rasterState.GetAddressOf());

		rasterDesc.FillMode = D3D11_FILL_WIREFRAME;
		device->CreateRasterizerState(&rasterDesc, rasterStateWF.GetAddressOf());
	}

	void D3D11Renderer::InitShaders()
	{
		//create layout so the shader is aware of "what" we are passign in and in what order
		https://learn.microsoft.com/en-us/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(DXGIFORMAT%2FDXGI_FORMAT)%3Bk(DXGI_FORMAT)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
		D3D11_INPUT_ELEMENT_DESC layout[] =
		{
			//RGBA used as "Position" is a float4
			{"POSITION",0,DXGI_FORMAT::DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D11_INPUT_CLASSIFICATION::D3D11_INPUT_PER_VERTEX_DATA,0}

		};

		HRESULT hr = device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), inputLayout.GetAddressOf());
		
		if (FAILED(hr)) 
		{
			std::cout << "Failed to initialise vertex shader" << std::endl;
		}


	}


}
