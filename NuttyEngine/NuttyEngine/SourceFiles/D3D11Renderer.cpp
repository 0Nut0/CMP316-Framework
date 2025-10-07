#include "D3D11Renderer.h"
#include <iostream>
#include "SDL3/SDL_system.h"

namespace Nutty 
{

	Nutty::D3D11Renderer::D3D11Renderer(SDL_Window* wHnd)
	{

	
		std::cout << "I am Alive" << std::endl;

		//gets the native win32 window handle using the SDL version of it
		HWND hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(wHnd), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);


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


		D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;


		HRESULT hr = S_OK;
		const D3D_FEATURE_LEVEL featureLevels[] = 
		{
			D3D_FEATURE_LEVEL_11_1,
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0,
		};
	
		hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &device, nullptr, &context);

		if (FAILED(hr)) 
		{
			std::cout << "FAILED TO CREATE DIRECTX DEVICE" << std::endl;
		}



		hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)&factory);
		
		if (FAILED(hr)) 
		{
			std::cout << "FAILED TO CREATE IDXGI FACTORY" << std::endl;
		}


		hr = factory->CreateSwapChain(device, &desc, &swapChain);


		if (FAILED(hr)) 
		{
			std::cout << "FAILED TO CREATE SWAP CHAIN" << std::endl;
		}


		ID3D11Texture2D* backBuffer;
		swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBuffer);
		device->CreateRenderTargetView(backBuffer, NULL, &target);
		backBuffer->Release();
		backBuffer = 0;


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

		device->CreateTexture2D(&depthDesc, NULL, &depthStencilBuffer);

		D3D11_DEPTH_STENCIL_DESC depthStencilDesc;
		// Initialize the description of the stencil state.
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
		

		device->CreateDepthStencilState(&depthStencilDesc, &depthStencilState);
		context->OMSetDepthStencilState(depthStencilState, 1);

		// Initialise the depth stencil view.
		D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
		ZeroMemory(&depthStencilViewDesc, sizeof(depthStencilViewDesc));
		depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		depthStencilViewDesc.Texture2D.MipSlice = 0;

		// Create the depth stencil view.
		device->CreateDepthStencilView(depthStencilBuffer, &depthStencilViewDesc, &depthStencilView);
		context->OMSetRenderTargets(1, &target, depthStencilView);



		D3D11_RASTERIZER_DESC rasterDesc;
		// Setup the raster description which will determine how and what polygons will be drawn.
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

		// Create the rasterizer state from the description we just filled out.
		device->CreateRasterizerState(&rasterDesc, &rasterState);
		context->RSSetState(rasterState);

		//create raster state with wireframe enabled
		rasterDesc.FillMode = D3D11_FILL_WIREFRAME;
		device->CreateRasterizerState(&rasterDesc, &rasterStateWF);

		// Setup the viewport for rendering.
		viewport.Width = (float)1920;
		viewport.Height = (float)1080;
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		viewport.TopLeftX = 0.0f;
		viewport.TopLeftY = 0.0f;

		// Create the viewport.
		context->RSSetViewports(1, &viewport);

		// Setup the projection matrix.
		float fieldOfView = (float)DirectX::XM_PI / 4.0f;
		float screenAspect = (float)1920 / (float)1080;

		// Create the projection matrix for 3D rendering.
		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, nearPlane, farPlane);

		// Initialize the world matrix to the identity matrix.
		worldMatrix = DirectX::XMMatrixIdentity();

		// Create an orthographic projection matrix for 2D rendering.
		orthoMatrix = DirectX::XMMatrixOrthographicLH((float)1920, (float)1920, nearPlane, farPlane);










	

	}



	Nutty::D3D11Renderer::~D3D11Renderer()
	{
	

	}

	void Nutty::D3D11Renderer::beginScene()
	{
		float colour[4];
		//0, 1, 0.925
		colour[0] = 0.f;
		colour[1] = 1.f;
		colour[2] = 0.925f;
		colour[3] = 1.f;

		context->ClearRenderTargetView(target, colour);
		context->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);


	}

	void Nutty::D3D11Renderer::endScene()
	{
		swapChain->Present(0, 0);
	}


}
