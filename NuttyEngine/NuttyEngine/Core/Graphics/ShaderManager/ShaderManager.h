#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"
#include <map>
#include <memory>
#include <string>
namespace Nutty 
{
	//simple class to contain any shader instances used so the renderer is not responsible for them
	//this can later allow for custom shader implementations but for the time being will be kept simple
	
	class NuttyShaderManager 
	{
	public:

		NuttyShaderManager();
		~NuttyShaderManager();

		void CreateShader(std::string _name);
		std::shared_ptr<BaseShader> GetShader(std::string _name);

	private:

		std::map<std::string, std::shared_ptr<BaseShader>> shaders;
	};
}