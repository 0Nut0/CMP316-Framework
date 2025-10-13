#include "BaseShader.h"

namespace Nutty 
{
	
	ID3D10Blob BaseShader::GetBuffer()
	{
		return buffer.GetAddressOf();
	}

	void BaseShader::LoadAndCompileShader(ComPtr<ID3D10Device>& device, std::wstring shaderPath)
	{
		//function to compile HLSL file
		ComPtr<ID3DBlob> errorBlob = nullptr;
		HRESULT hr = D3DCompileFromFile(shaderPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", "vs_5_0", D3DCOMPILE_DEBUG, 0, buffer.GetAddressOf(), errorBlob.GetAddressOf());

		if (FAILED(hr))
		{
			std::cout << "Failed to Compile Shader" << std::endl << std::endl;
			if (errorBlob)
			{
				std::string errorMessage = (char*)errorBlob->GetBufferPointer();
				OutputDebugString(errorMessage.c_str());

			}
		}


	}


}

