#pragma once
//#include "DirectXMath.h"
#include "wrl.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#include <string>

using namespace Microsoft::WRL;
namespace Nutty 
{
	class BaseShader 
	{
	public:
		virtual void Init(ComPtr<ID3D10Device>& device, std::wstring shaderPath) = 0;
		ID3D10Blob* GetBuffer();
		void LoadAndCompileShader(ComPtr<ID3D10Device>& device, std::wstring shaderPath);


		virtual ~BaseShader() = default;

	protected:
	
		ComPtr<ID3D10Blob> buffer;


	};

}