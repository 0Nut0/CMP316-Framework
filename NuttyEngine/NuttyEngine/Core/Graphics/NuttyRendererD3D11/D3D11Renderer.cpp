//#include "D3D11Renderer.h"
//#include <iostream>
//#include "SDL3/SDL_system.h"
//
//namespace Nutty 
//{
//
//	NuttyD3D11Renderer::NuttyD3D11Renderer(SDL_Window* wHnd)
//	{
//		windowHandle = wHnd;
//		int w;
//		int h;
//
//		SDL_GetWindowSize(wHnd, &w, &h);
//
//		//create the viewport and create the matrices
//		viewport.Width = (float)w;
//		viewport.Height = (float)h;
//		viewport.MinDepth = 0.0f;
//		viewport.MaxDepth = 1.0f;
//		viewport.TopLeftX = 0.0f;
//		viewport.TopLeftY = 0.0f;
//
//
//		InitialiseSystem();
//
//		CreateRenderTargetView();
//		CreateDepthBuffer();
//		CreateDepthStencil();
//		CreateDepthStencilView();
//		CreateRasterStates();
//
//
//		context->RSSetViewports(1, &viewport);
//
//		float fieldOfView = (float)DirectX::XM_PI / 4.0f;
//		float screenAspect = (float)w / (float)h;
//
//		//move these to camera
//		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, nearPlane, farPlane);
//
//		worldMatrix = DirectX::XMMatrixIdentity();
//
//		orthoMatrix = DirectX::XMMatrixOrthographicLH((float)w, (float)h, nearPlane, farPlane);
//
//		std::wstring vsPath = L"Default_vs.cso";
//		std::wstring psPath = L"Default_ps.cso";
//
//		defaultShader = std::make_unique<DefaultShader>(*device.GetAddressOf(), *context.GetAddressOf(), vsPath, psPath);
//
//		defaultShader->Init();
//
//
//	}
//
//	void NuttyD3D11Renderer::InitialiseSystem()
//	{
//		//initialise core members, Factory, device etc.
//
//		//Factory
//		CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)factory.GetAddressOf());
//
//		//Device
//		D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
//
//		//feature levels we want to check for support of by our hardware
//		const D3D_FEATURE_LEVEL featureLevels[] =
//		{
//			D3D_FEATURE_LEVEL_11_1,
//			D3D_FEATURE_LEVEL_11_0,
//			D3D_FEATURE_LEVEL_10_1,
//			D3D_FEATURE_LEVEL_10_0,
//		};
//
//		//API call to create the device
//		D3D11CreateDevice(
//			nullptr, 
//			D3D_DRIVER_TYPE_HARDWARE, 
//			nullptr, 
//			0, 
//			featureLevels, 
//			ARRAYSIZE(featureLevels), 
//			D3D11_SDK_VERSION, 
//			device.GetAddressOf(), 
//			nullptr, 
//			context.GetAddressOf()
//		);
//
//		//Swap Chain
//
//		//Converts SDL window handle into the standard windows one
//		hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(windowHandle), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
//
//		//swap chain description
//		DXGI_SWAP_CHAIN_DESC desc;
//		ZeroMemory(&desc, sizeof(desc));
//		desc.BufferCount = 1;
//		desc.BufferDesc.Width = viewport.Width;
//		desc.BufferDesc.Height = viewport.Height;
//		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
//		desc.BufferDesc.RefreshRate.Numerator = 60;
//		desc.BufferDesc.RefreshRate.Denominator = 1;
//		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
//		desc.OutputWindow = hwnd;
//		desc.SampleDesc.Count = 1;
//		desc.SampleDesc.Quality = 0;
//		desc.Windowed = TRUE;
//
//		factory->CreateSwapChain(*device.GetAddressOf(), &desc, swapChain.GetAddressOf());
//
//
//
//
//	}
//
//	NuttyD3D11Renderer::~NuttyD3D11Renderer()
//	{
//	
//
//	}
//
//	void NuttyD3D11Renderer::SetWindowDimensions(float x, float y)
//	{
//		//takes in the new dimesions when the window is resized		
//		viewport.Width = x;
//		viewport.Height = y;
//
//		//resize the swap chains buffer to match new client size of the window (just the renderable part of the window)
//		swapChain->ResizeBuffers(0, x, y, DXGI_FORMAT_UNKNOWN, 0);
//
//		//doing so will destroy the buffers contained in the swap chain so we must recreate and set the render target and depth stencil
//		CreateRenderTargetView();
//		CreateDepthBuffer();
//		CreateDepthStencilView();
//
//
//		//std::cout << "WINDOW NEW X : " << x << " | WINDOW NEW Y : " << y << std::endl;
//
//	}
//
//	void NuttyD3D11Renderer::SetCameraSystem(Nutty::NuttyCameraSystem* _camSystem)
//	{
//		camSystem = _camSystem;
//	}
//
//	void NuttyD3D11Renderer::BindDepthStencilView()
//	{
//		//sets null render target and binds the dsv as the main one, used for depth mapping later for shadows
//
//		context->OMSetRenderTargets(0, nullptr, depthStencilView.Get());
//	}
//
//	D3D11_VIEWPORT NuttyD3D11Renderer::GetViewport()
//	{
//		return viewport;
//	}
//
//	ID3D11Device* NuttyD3D11Renderer::GetDevice()
//	{
//		return device.Get();
//	}
//
//	ID3D11DeviceContext* NuttyD3D11Renderer::GetDeviceContext()
//	{
//		return context.Get();
//	}
//
//	void NuttyD3D11Renderer::Render(entt::registry* _reg)
//	{
//		//clear the render target to be a nice lightblue. also clear the depth stencil for the new frame
//		float colour[4];
//		colour[0] = 0.53f;
//		colour[1] = 0.81f;
//		colour[2] = 0.92f;
//		colour[3] = 1.f;
//		context->ClearRenderTargetView(*target.GetAddressOf(), colour);
//		context->ClearDepthStencilView(*depthStencilView.GetAddressOf(), D3D11_CLEAR_DEPTH, 1.0f, 0);
//
//
//		auto meshView = _reg->view<Nutty::MeshComponent, Nutty::TransformComponent>();
//		
//		//get view matrix from theactive camera
//		DirectX::XMMATRIX view = camSystem->GetViewMatrix();
//		
//		for (auto& it : meshView) 
//		{
//			//ge this meshes transform
//			Nutty::TransformComponent* t = &meshView.get<Nutty::TransformComponent>(it);
//			Nutty::MeshComponent* m = &meshView.get<Nutty::MeshComponent>(it);
//
//			DirectX::XMMATRIX translation =DirectX::XMMatrixTranslation(t->position.x, t->position.y, t->position.z);
//			DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(t->scale.x, t->scale.y, t->scale.z);
//
//			t->WorldMatrix = translation * scale;
//			//only perform rendering for this if both components are present
//			if (m && t ) 
//			{
//				for (int k = 0; k < m->meshes.size(); k++) 
//				{
//					defaultShader->sendMeshData(&m->meshes[k]);
//					defaultShader->SetShaderParams(t->WorldMatrix, view, projectionMatrix, nullptr, &m->material);
//					defaultShader->render(m->meshes[k].indexCount);
//				
//				}
//			}
//			
//		}
//
//
//	
//
//		
//		//present final image to the swpa chain
//		swapChain->Present(0, 0);
//	}
//
//	void NuttyD3D11Renderer::CreateRenderTargetView()
//	{
//		ID3D11Texture2D* backBuffer;
//		HRESULT hr = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBuffer);
//		device->CreateRenderTargetView(backBuffer, NULL, target.GetAddressOf());
//		backBuffer->Release();
//
//	}
//
//
//	void NuttyD3D11Renderer::CreateDepthBuffer()
//	{
//		D3D11_TEXTURE2D_DESC depthDesc;
//		ZeroMemory(&depthDesc, sizeof(depthDesc));
//		depthDesc.Width = viewport.Width;
//		depthDesc.Height = viewport.Height;
//		depthDesc.MipLevels = 1;
//		depthDesc.ArraySize = 1;
//		depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
//		depthDesc.SampleDesc.Count = 1;
//		depthDesc.SampleDesc.Quality = 0;
//		depthDesc.Usage = D3D11_USAGE_DEFAULT;
//		depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
//		depthDesc.CPUAccessFlags = 0;
//		depthDesc.MiscFlags = 0;
//
//		device->CreateTexture2D(&depthDesc, NULL, depthStencilBuffer.GetAddressOf());
//		
//	}
//
//	void NuttyD3D11Renderer::CreateDepthStencil()
//	{
//		D3D11_DEPTH_STENCIL_DESC depthStencilDesc;
//		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
//		depthStencilDesc.DepthEnable = false;
//		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
//		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
//		depthStencilDesc.StencilEnable = true;
//		depthStencilDesc.StencilReadMask = 0xFF;
//		depthStencilDesc.StencilWriteMask = 0xFF;
//		depthStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
//		depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
//		depthStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
//		depthStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
//		depthStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
//		depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
//		depthStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
//		depthStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
//
//
//		device->CreateDepthStencilState(&depthStencilDesc, depthStencilState.GetAddressOf());
//		context->OMSetDepthStencilState(*depthStencilState.GetAddressOf(), 1);
//
//	}
//
//	void NuttyD3D11Renderer::CreateDepthStencilView()
//	{
//		D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
//		ZeroMemory(&depthStencilViewDesc, sizeof(depthStencilViewDesc));
//		depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
//		depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
//		depthStencilViewDesc.Texture2D.MipSlice = 0;
//
//		device->CreateDepthStencilView(*depthStencilBuffer.GetAddressOf(), &depthStencilViewDesc, depthStencilView.GetAddressOf());
//		context->OMSetRenderTargets(1, target.GetAddressOf(), *depthStencilView.GetAddressOf());
//
//
//	}
//
//	void NuttyD3D11Renderer::CreateRasterStates()
//	{
//		D3D11_RASTERIZER_DESC rasterDesc;
//		rasterDesc.AntialiasedLineEnable = false;
//		rasterDesc.CullMode = D3D11_CULL_NONE;
//		rasterDesc.DepthBias = 0;
//		rasterDesc.DepthBiasClamp = 0.0f;
//		rasterDesc.DepthClipEnable = true;
//		rasterDesc.FillMode = D3D11_FILL_SOLID;
//		rasterDesc.FrontCounterClockwise = true;
//		rasterDesc.MultisampleEnable = false;
//		rasterDesc.ScissorEnable = false;
//		rasterDesc.SlopeScaledDepthBias = 0.0f;
//
//		device->CreateRasterizerState(&rasterDesc, rasterState.GetAddressOf());
//		context->RSSetState(*rasterState.GetAddressOf());
//
//		rasterDesc.FillMode = D3D11_FILL_WIREFRAME;
//		device->CreateRasterizerState(&rasterDesc, rasterStateWF.GetAddressOf());
//	}
//
//
//
//
//}
