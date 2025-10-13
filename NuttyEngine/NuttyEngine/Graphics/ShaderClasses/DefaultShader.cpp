#include "DefaultShader.h"
namespace Nutty 
{
	DefaultShader::DefaultShader(ComPtr<ID3D11Device>& device, ComPtr<ID3D11DeviceContext>& context)
	{

	}

	void DefaultShader::Init(ComPtr<ID3D10Device>& device, std::wstring shaderPath)
	{
		//set up constant buffers
	}

	void DefaultShader::SetShaderParams()
	{
		//set params to pass to the shaders 
	}

	void DefaultShader::render()
	{
		//produces the final fram before present is called
	}

}
