#include "D3D11Renderer.h"
#include <iostream>
#include "SDL3/SDL_system.h"

namespace Nutty 
{

	D3D11Renderer::D3D11Renderer(SDL_Window* wHnd)
	{
		windowHandle = wHnd;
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

		createFactory();
		createDevice();
		createSwapChain();
		createRenderTargetView();
		createDepthBuffer();
		createDepthStencil();
		createDepthStencilView();
		createRasterStates();

		gContext.deviceContext = *context.GetAddressOf();
		gContext.device = *device.GetAddressOf();

		context->RSSetViewports(1, &viewport);

		float fieldOfView = (float)DirectX::XM_PI / 4.0f;
		float screenAspect = (float)w / (float)h;

		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, nearPlane, farPlane);

		worldMatrix = DirectX::XMMatrixIdentity();

		orthoMatrix = DirectX::XMMatrixOrthographicLH((float)w, (float)h, nearPlane, farPlane);

		std::wstring vsPath = L"Default_vs.cso";
		std::wstring psPath = L"Default_ps.cso";

		defaultShader = std::make_unique<DefaultShader>(*device.GetAddressOf(), *context.GetAddressOf(), vsPath, psPath);

		defaultShader->Init();


	}



	D3D11Renderer::~D3D11Renderer()
	{
	

	}

	void D3D11Renderer::beginScene()
	{
		//clears the window with a chosen colour and also clears the depth stencil
		float colour[4];
		colour[0] = 0.53f;
		colour[1] = 0.81f;
		colour[2] = 0.92f;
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

		//context->RSSetViewports(1, &viewport);
	
	
		//resize the swap chains buffer to match new client size of the window (just the renderable part of the window)
		swapChain->ResizeBuffers(0, x, y, DXGI_FORMAT_UNKNOWN, 0);

		//doing so will destroy the buffers contained in the swap chain so we must recreate and set the render target and depth stencil

		createRenderTargetView();
		createDepthBuffer();
		createDepthStencilView();


		std::cout << "WINDOW NEW X : " << x << " | WINDOW NEW Y : " << y << std::endl;

	}

	void D3D11Renderer::SetCameraSystem(Nutty::NuttyCameraSystem* _camSystem)
	{
		camSystem = _camSystem;
	}

	D3D11_VIEWPORT D3D11Renderer::GetViewport()
	{
		return viewport;
	}

	GraphicsContext* D3D11Renderer::GetGraphicsContext()
	{
		return &gContext;
	}

	void D3D11Renderer::render(entt::registry* _reg)
	{
		//sends data to the current shader
		//sets the shader params
		//calls to render on the current shader
		//get views to objects with mesh or light

		auto meshView = _reg->view<Nutty::MeshComponent, Nutty::TransformComponent>();
		//auto modelMeshView = _reg->view<Nutty::MeshModelComponent, Nutty::TransformComponent>();
		//auto lightView = _reg->view<Nutty::Light>();
		
		//get view matrix from theactive camera
		DirectX::XMMATRIX view = camSystem->GetViewMatrix();
		

		//view = DirectX::XMMatrixLookAtLH({ 0.f,0.f,-10.f }, { 0.f,0.f,1.f }, { 0.f,1.f,0.f });


		for (auto& it : meshView) 
		{
			//ge this meshes transform
			Nutty::TransformComponent* t = &meshView.get<Nutty::TransformComponent>(it);
			Nutty::MeshComponent* m = &meshView.get<Nutty::MeshComponent>(it);

			DirectX::XMMATRIX translation =DirectX::XMMatrixTranslation(t->position.x, t->position.y, t->position.z);
			DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(t->scale.x, t->scale.y, t->scale.z);

			t->WorldMatrix = translation * scale;
			//only perform rendering for this if both components are present
			if (m && t ) 
			{
				for (int k = 0; k < m->meshes.size(); k++) 
				{
					defaultShader->sendMeshData(&m->meshes[k]);
					defaultShader->SetShaderParams(t->WorldMatrix, view, projectionMatrix, nullptr, &m->material);
					defaultShader->render(m->meshes[k].indexCount);
				
				}
			}
			
		}


	

		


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
		desc.BufferDesc.Width = viewport.Width;
		desc.BufferDesc.Height = viewport.Height;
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
		HRESULT hr = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBuffer);
		device->CreateRenderTargetView(backBuffer, NULL, target.GetAddressOf());
		backBuffer->Release();

	}


	void D3D11Renderer::createDepthBuffer()
	{
		D3D11_TEXTURE2D_DESC depthDesc;
		ZeroMemory(&depthDesc, sizeof(depthDesc));
		depthDesc.Width = viewport.Width;
		depthDesc.Height = viewport.Height;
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
		depthStencilDesc.DepthEnable = false;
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
		rasterDesc.CullMode = D3D11_CULL_NONE;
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


}
