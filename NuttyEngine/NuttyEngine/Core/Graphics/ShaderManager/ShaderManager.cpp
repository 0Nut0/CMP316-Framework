#include "ShaderManager.h"
namespace Nutty 
{
	NuttyShaderManager::NuttyShaderManager()
	{

	}

	NuttyShaderManager::~NuttyShaderManager()
	{
		
	}

	void NuttyShaderManager::CreateShader(std::string _name)
	{
		shaders.insert(std::pair<std::string, std::shared_ptr<BaseShader>>(_name, std::make_shared<BaseShader>()));
	}
	

	std::shared_ptr<BaseShader> NuttyShaderManager::GetShader(std::string _name)
	{
		return shaders.at(_name);
	}
}
