
#pragma once
#include "bgfx/bgfx.h"
#include "glm/glm.hpp"



namespace Nutty 
{

	class BaseShader 
	{
	public:
		BaseShader();
		~BaseShader();
		void SetMatrices(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection);
		void SubmitToRenderer();
		void Init();
		void ShutDown();
		void loadShaders(const char* _vs, const char* _ps);
	private:

		bgfx::ProgramHandle shaderProgramHandle;
		uint64_t renderStates;

		bgfx::UniformHandle matrixArray;
		glm::mat4* matrices;

		bgfx::ShaderHandle vsh;
		bgfx::ShaderHandle psh;


	};

}