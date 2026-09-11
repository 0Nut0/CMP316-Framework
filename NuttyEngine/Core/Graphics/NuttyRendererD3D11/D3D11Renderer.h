//#pragma once
//#include "DirectXMath.h"
//#include "SDL3/SDL.h"
////#include "ID3D11Renderer.h"
//#include "ShaderClasses/DefaultShader.h"
//#include <memory>
//#include "MeshComponent.h"
//#include "TransformComponent.h"
//#include "CameraSystem/CameraSystem.h"
//
//using namespace Microsoft::WRL;
//namespace Nutty
//{
//	//class for 3D Renderer using DirectX11
//	class NuttyD3D11Renderer : public NuttyID3D11Renderer
//	{
//	public:
//		
//		NuttyD3D11Renderer(SDL_Window* wHnd);
//		~NuttyD3D11Renderer();
//
//		//internal use by the engine
//		void SetWindowDimensions(float x , float y);
//		void SetCameraSystem(Nutty::NuttyCameraSystem* _camSystem);
//		void BindDepthStencilView();
//		D3D11_VIEWPORT GetViewport();
//		
//		ID3D11Device* GetDevice();
//		ID3D11DeviceContext* GetDeviceContext();
//		
//
//		//called by the game
//		void Render(entt::registry* _reg) override;
//
//	private:
//
//		//set up functions
//		void InitialiseSystem();
//
//		void CreateRenderTargetView();
//		void CreateDepthBuffer();
//		void CreateDepthStencil();
//		void CreateDepthStencilView();
//		void CreateRasterStates();
//
//	private:
//
//
//		NuttyCameraSystem* camSystem;
//		//using Microsoft::wrl::ComPtr as D3d objects are all interfaces and they auto release when out of scope
//		ComPtr<IDXGISwapChain> swapChain;
//		ComPtr<ID3D11Device> device;
//		ComPtr<ID3D11DeviceContext> context;
//		ComPtr<IDXGIFactory2> factory;
//		ComPtr<ID3D11RenderTargetView> target;
//
//
//		ComPtr<ID3D11Texture2D> depthStencilBuffer;
//		ComPtr<ID3D11DepthStencilState> depthStencilState;
//		ComPtr<ID3D11DepthStencilView> depthStencilView;
//		ComPtr<ID3D11RasterizerState> rasterState;
//		ComPtr<ID3D11RasterizerState> rasterStateWF;
//
//
//		std::unique_ptr<DefaultShader> defaultShader;
//
//
//
//
//		D3D11_VIEWPORT viewport;
//
//
//
//		
//		SDL_Window* windowHandle;
//		float fieldOfView = 90.f;
//		float screenAspect;
//		float nearPlane = 0.1f;
//		float farPlane =1000.f;
//
//		DirectX::XMMATRIX projectionMatrix;
//		DirectX::XMMATRIX worldMatrix;
//		DirectX::XMMATRIX orthoMatrix;
//
//		//win32 api window handle
//		HWND hwnd;
//
//
//
//
//	};
//
//};