#include "D3D11Renderer.h"
#include <iostream>
#include "SDL3/SDL_system.h"

Nutty::D3D11Renderer::D3D11Renderer(SDL_Window* wHnd)
{

	
	std::cout << "I am Alive" << std::endl;
	DXGI_SWAP_CHAIN_DESC desc;
	ZeroMemory(&desc, sizeof(desc));

	HWND hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(wHnd), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);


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


	D3D_FEATURE_LEVEL featureLevels = D3D_FEATURE_LEVEL_11_0;


	HRESULT hr = S_OK;
	D3D_FEATURE_LEVEL featureLevel[] = 
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0,
		D3D_FEATURE_LEVEL_10_1,
		D3D_FEATURE_LEVEL_10_0,
	};
	

	IDXGISwapChain* swapChain;
	ID3D11Device* device;
	ID3D11DeviceContext* context;
	D3D_FEATURE_LEVEL selectedFeatureLevel;

	

}

Nutty::D3D11Renderer::~D3D11Renderer()
{

}

void Nutty::D3D11Renderer::func()
{
	std::cout << "i am a non static object" << std::endl;



}
