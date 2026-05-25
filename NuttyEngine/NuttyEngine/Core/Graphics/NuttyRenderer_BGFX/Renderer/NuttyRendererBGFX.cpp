#include "NuttyRendererBGFX.h"
#include "SDL3/SDL.h"
#include "bgfx/bgfx.h"
#include "Components/MeshComponent.h"

namespace Nutty 
{

	NuttyRendererBGFX::NuttyRendererBGFX() 
	{
		/*vertexLayout = new bgfx::VertexLayout();
		programHandle = new bgfx::ProgramHandle();*/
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
		
		init.platformData.nwh = window;
		init.resolution = res;
		init.deviceId = 0;
		init.type = bgfx::RendererType::Direct3D12;
		init.vendorId = BGFX_PCI_ID_NONE;
		bgfx::init(init);


		//setup the vertex layout for the renderer
		vertexLayout->begin()
			.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Normal, 3, bgfx::AttribType::Float, true)
			.add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float, true)
			.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Float, true)
			.end();

		//clear the viewport, depth buffer and depth stencil
		bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030ff, 1.0f, 0);



	}
	void NuttyRendererBGFX::Shutdown() 
	{
		bgfx::shutdown();
		delete vertexLayout;
	}

	void NuttyRendererBGFX::Render(entt::registry* _reg) 
	{
		auto meshes = _reg->view<MeshComponent>();

		//perform shader calls, passing renderer ref
		
		
		bgfx::frame();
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