
#include "d3d11.h"
#include "dxgi.h"
#include "DirectXMath.h"
#include "SDL3/SDL.h"
#include "dxgi1_2.h"
#include "ID3D11Renderer.h"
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



	private:
		IDXGISwapChain* swapChain;
		ID3D11Device* device;
		ID3D11DeviceContext* context;
		IDXGIFactory2* factory;
		ID3D11RenderTargetView* target;
		ID3D11Texture2D* depthStencilBuffer;
		ID3D11DepthStencilState* depthStencilState;
		ID3D11DepthStencilView* depthStencilView;
		ID3D11RasterizerState* rasterState;
		ID3D11RasterizerState* rasterStateWF;
		D3D11_VIEWPORT viewport;

		float fieldOfView = 90.f;
		float screenAspect;
		float nearPlane = 1.f;
		float farPlane =100.f;

		DirectX::XMMATRIX projectionMatrix;
		DirectX::XMMATRIX worldMatrix;
		DirectX::XMMATRIX orthoMatrix;



	};

};