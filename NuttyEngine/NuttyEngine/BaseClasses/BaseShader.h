#pragma once
//#include "DirectXMath.h"
#include "wrl.h"
#include "d3d11.h"
#include "dxgi.h"

#include "dxgi1_2.h"
#include "d3dcompiler.h"
#include <string>
#include "DirectXMath.h"
using namespace Microsoft::WRL;
namespace Nutty 
{
	struct MatrixBuffer 
	{
		DirectX::XMMATRIX world;
		DirectX::XMMATRIX view;
		DirectX::XMMATRIX projection; 
	};

	struct Light 
	{
		
	};
	
	struct LightBuffer 
	{
		
	};

	class BaseShader 
	{
	public:
		virtual void Init() = 0;
		ID3D11VertexShader* GetVS();
		ID3D11PixelShader* GetPS();
		ID3DBlob* LoadAndCompileShader(ComPtr<ID3D11Device>& device, std::wstring shaderName);


		virtual ~BaseShader() = default;

	protected:
		
		ComPtr<ID3D11VertexShader> vShader;
		ComPtr<ID3D11PixelShader> pShader;

		ComPtr<ID3D10Buffer> matrixBuffer;



	};

}