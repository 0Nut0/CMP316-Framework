#pragma once

#include "PrivateInterfaces/INuttyRenderer.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"
struct SDL_Window;
struct MeshComponent;

namespace bgfx
{
	struct VertexLayout;
	struct ProgramHandle;
}

namespace Nutty 
{

	//https://bkaradzic.github.io/bgfx/build.html#quick-start bgfx quick start guide

	class NuttyFrameBuffer;
	class NuttyShaderManager;
	class NuttyResourceManager;

	struct NuttyRenderInfoComponent;

	class NuttyRendererBGFX : public INuttyRenderer
	{
	public:

		NuttyRendererBGFX();
		NuttyRendererBGFX(SDL_Window* _whnd, NuttyShaderManager* _shaderManager);
		~NuttyRendererBGFX();

		void Init();
		void Shutdown();

		void Render(entt::registry* _reg) override;
		void BeginImGui() override;
		void SetRenderWidth(float width);
		void SetRenderHeight(float height);
		void SetDebug(bool _debug);
		void SetResourceManager(NuttyResourceManager* _resourceManager);

		const bgfx::Stats* GetStats();

		const bgfx::VertexLayout* GetVertexLayout();

		void resize();

	private:
		float n_renderWidth;
		float n_renderHeight;
		bool n_debug;
		SDL_Window* window;

		NuttyFrameBuffer* frameBuffer;

		bgfx::VertexLayout* vertexLayout;
		bgfx::ProgramHandle* programHandle;


		NuttyShaderManager* shaderManager;
		NuttyResourceManager* resourceManager;
		
		


	};
}


