#pragma once
#include "DirectXMath.h"
#include "SDL3/SDL.h"
#include "ID3D11Renderer.h"
#include "ShaderClasses/DefaultShader.h"
#include <memory>
#include "MeshComponent.h"
#include "TransformComponent.h"
#include "CameraSystem/CameraSystem.h"

using namespace Microsoft::WRL;
namespace Nutty
{
	//class for 3D Renderer using DirectX11
	class D3D11Renderer : public ID3D11Renderer
	{
	public:
		
		D3D11Renderer(SDL_Window* wHnd);
		~D3D11Renderer();

		
		void beginScene() override;
		void endScene() override;
		
		void SetWindowDimensions(float x , float y) override;
		void SetCameraSystem(Nutty::NuttyCameraSystem* _camSystem);
		D3D11_VIEWPORT GetViewport() override;
		GraphicsContext* GetGraphicsContext() override;

		void render(entt::registry* _reg) override;

		//set up functions
		void createFactory();
		void createDevice();
		void createSwapChain();
		void createRenderTargetView();
		void createDepthBuffer();
		void createDepthStencil();
		void createDepthStencilView();
		void createRasterStates();


	private:

		GraphicsContext gContext;
		NuttyCameraSystem* camSystem;
		//using Microsoft::wrl::ComPtr as D3d objects are all interfaces and they auto release when out of scope
		ComPtr<IDXGISwapChain> swapChain;
		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> context;
		ComPtr<IDXGIFactory2> factory;
		ComPtr<ID3D11RenderTargetView> target;


		ComPtr<ID3D11Texture2D> depthStencilBuffer;
		ComPtr<ID3D11DepthStencilState> depthStencilState;
		ComPtr<ID3D11DepthStencilView> depthStencilView;
		ComPtr<ID3D11RasterizerState> rasterState;
		ComPtr<ID3D11RasterizerState> rasterStateWF;


		std::unique_ptr<DefaultShader> defaultShader;




		D3D11_VIEWPORT viewport;



		
		SDL_Window* windowHandle;
		float fieldOfView = 90.f;
		float screenAspect;
		float nearPlane = 0.1f;
		float farPlane =1000.f;

		DirectX::XMMATRIX projectionMatrix;
		DirectX::XMMATRIX worldMatrix;
		DirectX::XMMATRIX orthoMatrix;

		//win32 api window handle
		HWND hwnd;




	};

};