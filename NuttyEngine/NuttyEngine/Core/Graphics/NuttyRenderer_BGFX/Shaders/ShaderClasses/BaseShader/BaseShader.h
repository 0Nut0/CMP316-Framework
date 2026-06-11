
#pragma once
#include "bgfx/bgfx.h"
#include "glm/glm.hpp"



namespace Nutty 
{
	class NuttyRendererBGFX;
	class NuttyFileLoader;
	class NuttyResourceManager;
	class NuttyECS;

	struct NuttyResourceInfoComponent;
	struct NuttyEntity;

	class BaseShader 
	{
	public:
		BaseShader();
		~BaseShader();
		void SetParameters(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection);
		void SubmitToRenderer(NuttyEntity* _entity,NuttyResourceManager* _resourceManager, NuttyRendererBGFX* _renderer, NuttyECS* _ecs);
		void Init();
		void ShutDown();
		void loadShaders(const char* _vs, const char* _ps, NuttyFileLoader* _fileLoader);
	private:

		uint64_t renderStates;

		bgfx::UniformHandle u_worldMatrix;
		bgfx::UniformHandle u_viewMatrix;
		bgfx::UniformHandle u_projectionMatrix;

		bgfx::UniformHandle u_sampler;


		bgfx::ShaderHandle vsh;
		bgfx::ShaderHandle psh;

		bgfx::ProgramHandle program;


	};

}