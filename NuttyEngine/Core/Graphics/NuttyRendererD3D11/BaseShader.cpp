#include "BaseShader.h"
#include <iostream>
namespace Nutty 
{
	ID3D11VertexShader* BaseShader::GetVS()
	{
		return *vShader.GetAddressOf();
	}
	ID3D11PixelShader* BaseShader::GetPS()
	{
		return *pShader.GetAddressOf();
	}
	ID3DBlob* BaseShader::LoadAndCompileShader(ComPtr<ID3D11Device>& device, std::wstring shaderName)
	{	
		////function to compile HLSL file
		ID3DBlob* shaderBlob = nullptr;
		//ID3DBlob* errorBlob = nullptr;

		//LPCWSTR shader = shaderName.c_str();
		////HRESULT hr = D3DReadFileToBlob(shader, &shaderBlob);

		//if (FAILED(hr))
		//{
		//	std::cout << "Failed to Compile Shader" << std::endl << std::endl;
		//	
		//}

		return shaderBlob;
	}




}

