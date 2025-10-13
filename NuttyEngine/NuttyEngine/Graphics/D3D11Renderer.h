
#include "d3d11.h"
#include "dxgi.h"
#include "DirectXMath.h"
#include "SDL3/SDL.h"
#include "dxgi1_2.h"
#include "ID3D11Renderer.h"
#include "wrl.h"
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



		//set up functions
		void createFactory();
		void createDevice();
		void createSwapChain();
		void createRenderTargetView();
		void createDepthBuffer();
		void createDepthStencil();
		void createDepthStencilView();
		void createRasterStates();
		void InitShaders();

	private:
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

		ComPtr<ID3D11InputLayout> inputLayout;
		ComPtr<ID3D10Blob> vertexShaderBuffer;


		D3D11_VIEWPORT viewport;




		SDL_Window* windowHandle;
		float fieldOfView = 90.f;
		float screenAspect;
		float nearPlane = 1.f;
		float farPlane =100.f;

		DirectX::XMMATRIX projectionMatrix;
		DirectX::XMMATRIX worldMatrix;
		DirectX::XMMATRIX orthoMatrix;

		//win32 api window handle
		HWND hwnd;




	};

};