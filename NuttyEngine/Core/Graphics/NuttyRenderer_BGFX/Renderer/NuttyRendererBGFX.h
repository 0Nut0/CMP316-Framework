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

	class NuttyFrameBuffer;
	class NuttyShaderManager;
	class NuttyResourceManager;
	class NuttyCameraSystem;

	struct NuttyRenderInfoComponent;

	class NuttyRendererBGFX : public INuttyRenderer
	{
	public:

		NuttyRendererBGFX();
		NuttyRendererBGFX(SDL_Window* _whnd,NuttyECS* _ecs, NuttyShaderManager* _shaderManager, NuttyCameraSystem* _cameraSystem);
		~NuttyRendererBGFX();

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


		void SetResourceManager(NuttyResourceManager* _resourceManager);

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
		NuttyFrameBuffer* frameBuffer;

		bgfx::VertexLayout* vertexLayout;
		bgfx::ProgramHandle* programHandle;


		NuttyShaderManager* shaderManager;
		NuttyResourceManager* resourceManager;
		NuttyCameraSystem* camSystem;
		
		glm::mat4 perspectiveProjectionMat;
		glm::mat4 orthoProjectionMat;

		float nearPlane;
		float farPlane;

	};
}


