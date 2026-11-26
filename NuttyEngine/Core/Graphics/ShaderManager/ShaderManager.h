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

		NuttyShaderManager() {};
		~NuttyShaderManager() {};


		template<typename T>
		inline void CreateShader(std::string _name)
		{
			shaders.insert(std::pair<std::string, std::shared_ptr<T>>(_name, std::make_shared<T>()));
		}

		template<typename T>
		inline T* GetShader(std::string _name)
		{
			if (!shaders.contains(_name)) 
			{
				return nullptr;
			}
			return (T*)shaders.at(_name).get();
		}
	
	private:
		std::map<std::string, std::shared_ptr<BaseShader>> shaders;
	};
}