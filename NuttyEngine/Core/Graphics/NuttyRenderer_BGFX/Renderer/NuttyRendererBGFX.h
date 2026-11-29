#pragma once

#include "PrivateInterfaces/INuttyRenderer.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"



struct SDL_Window;

namespace bgfx
{
	struct VertexLayout;
	struct ProgramHandle;
}

struct ImGuiIO;

namespace Nutty 
{

	//https://bkaradzic.github.io/bgfx/build.html#quick-start bgfx quick start guide

	class FrameBuffer;
	class ShaderManager;
	class ResourceManager;
	class NuttyCameraSystem;

	struct RenderInfoComponent;

	class RendererBGFX : public IRenderer
	{
	public:

		RendererBGFX();
		RendererBGFX(SDL_Window* _whnd,NuttyECS* _ecs, ShaderManager* _shaderManager, NuttyCameraSystem* _cameraSystem);
		~RendererBGFX();

		void Init();
		void Shutdown();
		void Reset();

		void Render() override;
		void BeginImGui() override;
		void SetRenderWidth(float width);
		void SetRenderHeight(float height);
		void SetPerspectiveNearPlane(float _near);
		void SetPerspectiveFarPlane(float _far);
		

		void SetDebug(bool _debug);
		void SetDrawBoundingBoxes(bool _drawBounds);


		void SetResourceManager(ResourceManager* _resourceManager);

		const glm::mat4 GetPerspectiveProjectionMatrix();
		const glm::mat4 GetOrthoProjectionMatrix();
		const bgfx::Stats* GetStats();

		const bgfx::VertexLayout* GetVertexLayout();

		void resize();

	private:

		float n_renderWidth;
		float n_renderHeight;
		bool n_debug;
		bool drawBoundBoxes;
		SDL_Window* window;
		ImGuiIO* io;
		NuttyECS* ecs;
		FrameBuffer* frameBuffer;

		bgfx::VertexLayout* vertexLayout;
		bgfx::ProgramHandle* programHandle;


		ShaderManager* shaderManager;
		ResourceManager* resourceManager;
		NuttyCameraSystem* camSystem;
		
		glm::mat4 perspectiveProjectionMat;
		glm::mat4 orthoProjectionMat;

		float nearPlane;
		float farPlane;

	};
}


