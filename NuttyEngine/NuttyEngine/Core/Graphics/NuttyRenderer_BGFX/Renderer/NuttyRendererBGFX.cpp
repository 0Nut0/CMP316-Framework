#include "NuttyRendererBGFX.h"
#include "SDL3/SDL.h"
#include "bgfx/bgfx.h"
#include "Components/MeshComponent.h"

namespace Nutty 
{

	NuttyRendererBGFX::NuttyRendererBGFX() 
	{
	
	}

	NuttyRendererBGFX::NuttyRendererBGFX(SDL_Window* _whnd)
	{
		window = _whnd;
	}

	NuttyRendererBGFX::~NuttyRendererBGFX()
	{
	
	}

	void NuttyRendererBGFX::Init() 
	{
		bgfx::Init init;
		bgfx::Resolution res;
		res.format = bgfx::TextureFormat::RGBA32F;
		res.height = n_renderHeight;
		res.width = n_renderWidth;
		res.numBackBuffers = 2;
		res.maxFrameLatency = 10.f;
		res.debugTextScale = 1.f;
		
		init.resolution = res;
		init.deviceId = 0;
		init.type = bgfx::RendererType::Direct3D12;
		init.vendorId = BGFX_PCI_ID_NONE;
		bgfx::init(init);


	}
	void NuttyRendererBGFX::Shutdown() 
	{
		bgfx::shutdown();
	}

	void NuttyRendererBGFX::Render(entt::registry* _reg) 
	{
		auto meshes = _reg->view<MeshComponent>();

		/*for (auto& it : meshes) 
		{
			it
		}*/

	}


	void NuttyRendererBGFX::SetRenderWidth(float _width)
	{
		n_renderWidth = _width;
	}
	void NuttyRendererBGFX::SetRenderHeight(float _height)
	{
		n_renderHeight = _height;
	}
	void NuttyRendererBGFX::SetDebug(bool _debug)
	{
		n_debug = _debug;
	}
}