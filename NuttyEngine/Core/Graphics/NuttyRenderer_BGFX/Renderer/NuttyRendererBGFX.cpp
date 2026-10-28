#include "NuttyRendererBGFX.h"
#include "SDL3/SDL.h"
#include "bgfx/bgfx.h"
#include "Components/MeshComponent.h"
#include "Windows.h"
#include "imgui.h"
#include "FrameBuffer.h"
#include "d3d11.h"
#include "Components/RenderInfoComponent.h"
#include "Systems/ECS/NuttyECS.h"
#include "Graphics/ShaderManager/ShaderManager.h"

#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/gtc/matrix_transform.hpp"
#include "ResourceManager/ResourceManager.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/GUIShader/NuttyGuiShader.h"
#include "imgui_impl_sdl3.h"
#include "Systems/CameraSystem/CameraSystem.h"
#include "Components/TransformComponent.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BoundsShader/BoundingBoxShader.h"
#include "Components/ResourceInfoComponent.h"

namespace Nutty 
{

	NuttyRendererBGFX::NuttyRendererBGFX() 
	{
		

	}

	NuttyRendererBGFX::NuttyRendererBGFX(SDL_Window* _whnd, NuttyECS* _ecs, NuttyShaderManager* _shaderManager ,NuttyCameraSystem* _cameraSystem)
	{
		ecs = _ecs;
		window = _whnd;
		shaderManager = _shaderManager;
		camSystem = _cameraSystem;
		vertexLayout = new bgfx::VertexLayout();
		//setup the vertex layout for the renderer
		vertexLayout->begin()
			.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Normal, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Float, true)
			.end();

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
		init.vendorId  = BGFX_PCI_ID_NONE;
		
		bgfx::init(init);
		
		const bgfx::Caps* caps = bgfx::getCaps();
		
		//clear the viewport, depth buffer and depth stencil
		bgfx::setViewRect(0, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);
		bgfx::setViewRect(1, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);


		const bgfx::InternalData* dat = bgfx::getInternalData();
		ID3D11Device* device = (ID3D11Device*)dat->context;
		ID3D11DeviceContext* context;
		device->GetImmediateContext(&context);


		shaderManager->GetShader<NuttyGUIShader>("ImGuiShader")->SetVertexLayout(*vertexLayout);
		shaderManager->GetShader<BaseShader>("DefaultShader")->SetVertexLayout(*vertexLayout);
		shaderManager->GetShader<NuttyBoundingBoxShader>("BoundsShader")->SetVertexLayout(*vertexLayout);

		io = &ImGui::GetIO();

		perspectiveProjectionMat = (glm::perspective(glm::radians(45.f), n_renderWidth / n_renderHeight, nearPlane, farPlane));
		orthoProjectionMat = glm::ortho(0.f, io->DisplaySize.x, io->DisplaySize.y, 0.f, -1.f, 1.f);
		drawBoundBoxes = true;
	}
	void NuttyRendererBGFX::Shutdown() 
	{
		bgfx::discard();
		bgfx::shutdown();
		delete vertexLayout;
		delete frameBuffer;
	}
	void NuttyRendererBGFX::Reset() 
	{
		bgfx::reset(n_renderWidth, n_renderHeight);

		bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0xADD8E6FF, 1.0f, 0u);
		bgfx::setViewClear(1, BGFX_CLEAR_NONE, 0xADD8E6FF, 1.0f, 0u);
		bgfx::touch(0);
		bgfx::touch(1);

	}

	void NuttyRendererBGFX::Render()	
	{
		auto renderables = ecs->Registry()->view<NuttyRenderInfoComponent>();



		bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0xADD8E6FF, 1.0f, 0u);
		bgfx::setViewClear(1, BGFX_CLEAR_NONE, 0xADD8E6FF, 1.0f, 0u);

		bgfx::touch(0);
		bgfx::touch(1);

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
			NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(it);
			NuttyRenderInfoComponent* renderable = ecs->GetComponent<NuttyRenderInfoComponent>(it);
			NuttyResourceInfoComponent* resourceInfo = ecs->GetComponent<NuttyResourceInfoComponent>(it);
			NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(it);
			NuttyMesh* mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();
			NuttyMaterial* material = resourceManager->GetModelMaterial(resourceInfo->resourceID)->GetPtr();

			//render sky first
			BaseShader* shader = shaderManager->GetShader<BaseShader>(renderable->shader);
			NuttyBoundingBoxShader* boundsShader = shaderManager->GetShader<NuttyBoundingBoxShader>("BoundsShader");
			glm::mat4 view = camSystem->GetViewMatrix();



			if (resourceInfo->resourceID.contains("Sky") && mesh && material && renderable->visible) 
			{
				shader->SetState(BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A);
				shader->SetSamplerState(BGFX_SAMPLER_MIN_ANISOTROPIC |BGFX_SAMPLER_MAG_ANISOTROPIC);
			

				

				glm::mat4 skyWorld = glm::identity<glm::mat4>();
				glm::vec3 camPosition = camSystem->GetCamPosition();

				glm::mat4 skyView = glm::translate(view, -camPosition);
				skyWorld = glm::translate(skyWorld, camPosition);
				//world *= camPosition;

				shader->SetViewTransform(skyView, perspectiveProjectionMat, 0);
				shader->SetWorldMatrix(skyWorld);

				shader->SubmitToRenderer(mesh, material, 0);

				continue;
			}


			if ((renderable && resourceInfo && transform) && renderable->visible && mesh)
			{

				uint64_t renderState = BGFX_STATE_WRITE_RGB
					| BGFX_STATE_WRITE_A
					| BGFX_STATE_WRITE_Z
					| BGFX_STATE_DEPTH_TEST_LESS;

				

				switch (renderable->topology)
				{
				case NuttyTopology::TRI_STRIP:
					renderState |= BGFX_STATE_PT_TRISTRIP;
					break;
				case NuttyTopology::POINT:
					renderState |= BGFX_STATE_PT_POINTS;
					break;
				case NuttyTopology::LINE:
					renderState |= BGFX_STATE_PT_LINES;
					break;
				};


				shader->SetState(renderState);
				shader->SetSamplerState(BGFX_SAMPLER_MIN_ANISOTROPIC | BGFX_SAMPLER_MAG_ANISOTROPIC);

				shader->SetWorldMatrix(transform->world);
				shader->SetViewTransform(view, perspectiveProjectionMat, 0);
				shader->SubmitToRenderer(mesh, material, 0);

				if (drawBoundBoxes)
				{
					//shader->DrawMeshBounds(transform->world, 0, mesh);

					renderState = BGFX_STATE_PT_LINES | BGFX_STATE_WRITE_RGB | BGFX_STATE_DEPTH_TEST_LESS;
					boundsShader->SetState(renderState);
					boundsShader->SetViewTransform(view, perspectiveProjectionMat, 0);
					boundsShader->SetWorldMatrix(transform->world);
					boundsShader->SubmitToRenderer(mesh,nullptr,0);
				}

			}
	
			
		}
		//render Gui
		ImGui::Render();

		NuttyGUIShader* guiShader = shaderManager->GetShader<NuttyGUIShader>("ImGuiShader");

		//MOVE THIS INSIDE SHADER SUBMIT CALL https://github.com/laxcat/bgfx-imgui-starter/blob/main/imgui_impl_bgfx.cpp
		guiShader->SetState(BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_BLEND_FUNC(BGFX_STATE_BLEND_SRC_ALPHA, BGFX_STATE_BLEND_INV_SRC_ALPHA));
		guiShader->SetSamplerState(BGFX_SAMPLER_MIN_ANISOTROPIC);

		glm::mat4 guiWorld = glm::identity<glm::mat4>();
		glm::mat4 guiView = glm::identity<glm::mat4>();

		guiShader->SetWorldMatrix(guiWorld);
		guiShader->SetViewTransform(guiView, orthoProjectionMat,1);
		guiShader->SubmitToRenderer(nullptr, nullptr,1);



		bgfx::frame();

	}

	void NuttyRendererBGFX::BeginImGui()
	{
		ImGuiIO& io = ImGui::GetIO();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

	}

	void NuttyRendererBGFX::resize()
	{
		//resize views and backbuffer
		bgfx::setViewRect(0, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);
		bgfx::setViewRect(1, 0, 0, (uint16_t)n_renderWidth, (uint16_t)n_renderHeight);


		//also recalculate projection matrices
		perspectiveProjectionMat = (glm::perspective(glm::radians(45.f), n_renderWidth / n_renderHeight, nearPlane, farPlane));
		orthoProjectionMat = glm::ortho(0.f, io->DisplaySize.x, io->DisplaySize.y, 0.f, -1.f, 1.f);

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
	void NuttyRendererBGFX::SetPerspectiveNearPlane(float _near)
	{
		nearPlane = _near;
	}
	void NuttyRendererBGFX::SetPerspectiveFarPlane(float _far)
	{
		farPlane = _far;
	}

	void NuttyRendererBGFX::SetDebug(bool _debug)
	{
		n_debug = _debug;
	}
	void NuttyRendererBGFX::SetDrawBoundingBoxes(bool _drawBounds)
	{
		drawBoundBoxes = _drawBounds;
	}
	void NuttyRendererBGFX::SetResourceManager(NuttyResourceManager* _resourceManager)
	{
		resourceManager = _resourceManager;
	}
	const glm::mat4 NuttyRendererBGFX::GetPerspectiveProjectionMatrix()
	{
		return perspectiveProjectionMat;
	}
	const glm::mat4 NuttyRendererBGFX::GetOrthoProjectionMatrix()
	{
		return orthoProjectionMat;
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