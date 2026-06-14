#include "NuttyRendererBGFX.h"
#include "SDL3/SDL.h"
#include "bgfx/bgfx.h"
#include "Components/MeshComponent.h"
#include "Windows.h"
#include "imgui.h"
#include "FrameBuffer.h"
#include "d3d11.h"
#include "Components/RenderInfoComponent.h"
#include "Systems/ECS/ECS.h"
#include "Graphics/ShaderManager/ShaderManager.h"
#include "glm/gtc/matrix_transform.hpp"
#include "ResourceManager/ResourceManager.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/GUIShader/NuttyGuiShader.h"
#include "imgui_impl_sdl3.h"

namespace Nutty 
{

	NuttyRendererBGFX::NuttyRendererBGFX() 
	{
		/*vertexLayout = new bgfx::VertexLayout();
		programHandle = new bgfx::ProgramHandle();*/
	}

	NuttyRendererBGFX::NuttyRendererBGFX(SDL_Window* _whnd, NuttyShaderManager* _shaderManager)
	{
		window = _whnd;
		shaderManager = _shaderManager;
	}

	NuttyRendererBGFX::~NuttyRendererBGFX()
	{
	
	}

	void NuttyRendererBGFX::Init() 
	{
		bgfx::Init init;
		bgfx::Resolution res;
		
		res.formatColor = bgfx::TextureFormat::RGBA8;
		res.height = n_renderHeight;
		res.width = n_renderWidth;
		res.numBackBuffers = 1u;
		res.maxFrameLatency = 10u;
		res.debugTextScale = 1u;
		
		
		HWND hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

		init.platformData.nwh = hwnd;
		init.resolution = res;
		init.deviceId = 0;
		init.type = bgfx::RendererType::Direct3D11;
		init.vendorId = BGFX_PCI_ID_NVIDIA;
		
		bgfx::init(init);
		
		const bgfx::Caps* caps = bgfx::getCaps();
		
		//frameBuffer = new NuttyFrameBuffer(1024.f, 1024.f);


		//set the view with id 0's frame buffer
		
		//clear the viewport, depth buffer and depth stencil
		bgfx::setViewRect(0, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);
		bgfx::setViewRect(1, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);

		vertexLayout = new bgfx::VertexLayout();
		//setup the vertex layout for the renderer
		vertexLayout->begin()
			.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Normal, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Float)
			.end();

		const bgfx::InternalData* dat = bgfx::getInternalData();
		ID3D11Device* device = (ID3D11Device*)dat->context;
		ID3D11DeviceContext* context;
		device->GetImmediateContext(&context);


		shaderManager->GetShader<NuttyGUIShader>("ImGuiShader")->SetVertexLayout(*vertexLayout);

	
	}
	void NuttyRendererBGFX::Shutdown() 
	{
		bgfx::shutdown();
		delete vertexLayout;
		delete frameBuffer;
	}

	void NuttyRendererBGFX::Render(entt::registry* _reg)	
	{
		auto renderables = _reg->view<NuttyRenderInfoComponent>();

		bgfx::setState( 
			  BGFX_STATE_WRITE_RGB
			| BGFX_STATE_WRITE_A
			| BGFX_STATE_WRITE_Z
			| BGFX_STATE_DEPTH_TEST_LESS
		
		);

		bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0xADD8E6FF, 1.0f, 0u);

		//bgfx::touch(0);
		if (n_debug)
		{
			bgfx::setDebug(BGFX_DEBUG_STATS);
		}
		else 
		{
			bgfx::setDebug(BGFX_DEBUG_NONE);

		}
		
		for (auto it : renderables) 
		{
			NuttyRenderInfoComponent* renderable = &renderables->get(it);
			NuttyResourceInfoComponent* resourceInfo = _reg->try_get<NuttyResourceInfoComponent>(it);
			NuttyEntity entity = _reg->get<NuttyEntity>(it);
		
			if (renderable->visible) 
			{
				BaseShader* shader = shaderManager->GetShader<BaseShader>(renderable->shader);
				
				glm::mat4 proj = (glm::perspective(glm::radians(45.f), 1.777f, 0.1f, 1000.f));
				glm::mat4 view = (glm::lookAtLH(glm::vec3{ 0,0,0 }, glm::vec3{ 0,0,1 }, glm::vec3{ 0,1,0 }));
				glm::mat4 world = glm::identity<glm::mat4>();

				world = glm::translate(world, glm::vec3(0, 0, -2)) *glm::scale(world, glm::vec3(1, 1, 1));


				shader->SetWorldMatrix(world);
				shader->SetViewTransform(view, proj,0);
				shader->SubmitToRenderer(resourceInfo, resourceManager);
			}
			
		}

		
		//bgfx::setState(BGFX_STATE_DEPTH_TEST_ALWAYS);
		bgfx::setState(
			BGFX_STATE_WRITE_RGB
			| BGFX_STATE_WRITE_A
			| BGFX_STATE_BLEND_FUNC(BGFX_STATE_BLEND_SRC_ALPHA, BGFX_STATE_BLEND_INV_SRC_ALPHA)
		);

		NuttyGUIShader* guiShader = shaderManager->GetShader<NuttyGUIShader>("ImGuiShader");

		glm::mat4 guiWorld = glm::identity<glm::mat4>();
		glm::mat4 guiView = glm::identity<glm::mat4>();
		//glm::mat4 guiView = glm::orthoLH(0.f, 1920.f, 1080.f, 0.f, 0.1f, 1000.f);

		ImGuiIO& io = ImGui::GetIO();


		glm::mat4 guiProj = glm::ortho(0.f, io.DisplaySize.x, io.DisplaySize.y, 0.f, -1.f, 1.f);

		guiShader->SetWorldMatrix(guiWorld);
		guiShader->SetViewTransform(guiView, guiProj,1);
		ImGui::Render();
		guiShader->SubmitToRenderer(nullptr, nullptr);




		bgfx::frame();

		//ImGui::ShowDemoWindow();
	}

	void NuttyRendererBGFX::BeginImGui()
	{
		//render im gui stuff 
		//ImGui_ImplDX11_NewFrame();
		ImGuiIO& io = ImGui::GetIO();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

	}

	void NuttyRendererBGFX::resize()
	{
		//resize swapchain/backbuffer
		bgfx::reset(n_renderWidth, n_renderHeight);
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
	void NuttyRendererBGFX::SetResourceManager(NuttyResourceManager* _resourceManager)
	{
		resourceManager = _resourceManager;
	}
	const bgfx::Stats* NuttyRendererBGFX::GetStats()
	{
		return bgfx::getStats();
	}
	const bgfx::VertexLayout* NuttyRendererBGFX::GetVertexLayout()
	{
		return vertexLayout;
	}
}