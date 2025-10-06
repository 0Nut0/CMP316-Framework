
#include "d3d11.h"
#include "dxgi.h"
#include "DirectXMath.h"
#include "SDL3/SDL.h"
#include "dxgi1_2.h"

namespace Nutty
{
	//class for 3D Renderer using DirectX11
	class D3D11Renderer 
	{
	public:
		
		D3D11Renderer(SDL_Window* wHnd);
		~D3D11Renderer();

		void func();



	private:
		IDXGISwapChain* swapChain;
		ID3D11Device* device;
		ID3D11DeviceContext* context;
		IDXGIFactory2* factory;
		ID3D11RenderTargetView* target;

		ID3D11Resource* res;
	};

};