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



	

	}

	Nutty::D3D11Renderer::~D3D11Renderer()
	{

	}

	void Nutty::D3D11Renderer::func()
	{
		std::cout << "i am a non static object" << std::endl;



	}
}
