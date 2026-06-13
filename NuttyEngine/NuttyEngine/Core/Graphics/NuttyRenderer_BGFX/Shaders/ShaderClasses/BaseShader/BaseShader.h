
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
		// "U" means Uniform
		
		void U_SetMVP(glm::mat4 _world,glm::mat4 _view, glm::mat4 _projection);


		//void SetParameters(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection);
		void SubmitToRenderer(NuttyResourceInfoComponent* _resourceInfo,NuttyResourceManager* _resourceManager);
		void Init();
		void ShutDown();
		void loadShaders(const char* _vs, const char* _ps, NuttyFileLoader* _fileLoader);
	private:

		uint64_t renderStates;

		bgfx::UniformHandle u_mvp;

		bgfx::UniformHandle u_sampler;


		bgfx::ShaderHandle vsh;
		bgfx::ShaderHandle psh;

		bgfx::ProgramHandle program;

		bool isActive;


	};

}