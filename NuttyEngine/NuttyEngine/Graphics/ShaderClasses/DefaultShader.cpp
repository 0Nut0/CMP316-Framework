#include "DefaultShader.h"
#include <iostream>
namespace Nutty 
{
	DefaultShader::DefaultShader(ComPtr<ID3D11Device>& _device, ComPtr<ID3D11DeviceContext>& _context)
	{
		device = _device;
		context = _context;
	}

	void DefaultShader::Init(std::wstring _vShader, std::wstring _pShader)
	{
		//out\build\x64-debug\NuttyEngine\Shaders
		ComPtr<ID3DBlob> vsShaderBuffer = LoadAndCompileShader(device, _vShader);
		ComPtr<ID3DBlob> psShaderBuffer = LoadAndCompileShader(device, _pShader);


		device->CreateVertexShader(vsShaderBuffer.GetAddressOf(), vsShaderBuffer->GetBufferSize(), NULL, vShader.GetAddressOf());
		device->CreatePixelShader(psShaderBuffer.GetAddressOf(), vsShaderBuffer->GetBufferSize(), NULL, pShader.GetAddressOf());
		//create layout so the shader is aware of "what" we are passign in and in what order
		https://learn.microsoft.com/en-us/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(DXGIFORMAT%2FDXGI_FORMAT)%3Bk(DXGI_FORMAT)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
		D3D11_INPUT_ELEMENT_DESC layout[] =
		{
			//RGBA used as "Position" is a float4 for example
			{"POSITION",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
			{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
			{"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0}

		};

		HRESULT hr = device->CreateInputLayout(layout, ARRAYSIZE(layout), vsShaderBuffer->GetBufferPointer(), vsShaderBuffer->GetBufferSize(), inputLayout.GetAddressOf());

		if (FAILED(hr))
		{
			std::cout << "Failed to create input layout" << std::endl;
		}

		//initialise buffers that will be used and create a sampler state for the texture sampler
		https://learn.microsoft.com/en-us/windows/win32/api/d3d11/ns-d3d11-d3d11_buffer_desc?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(D3D11%2FD3D11_BUFFER_DESC)%3Bk(D3D11_BUFFER_DESC)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
		https://learn.microsoft.com/en-us/windows/win32/api/d3d11/ns-d3d11-d3d11_sampler_desc?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(D3D11%2FD3D11_SAMPLER_DESC)%3Bk(D3D11_SAMPLER_DESC)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
		D3D11_SAMPLER_DESC samplerDesc;

		


		//matrix buffer
		D3D11_BUFFER_DESC matBufferDesc;
		matBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		matBufferDesc.ByteWidth = sizeof(MatrixBuffer);
		matBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		matBufferDesc.CPUAccessFlags = 0;
		matBufferDesc.MiscFlags = 0;
		matBufferDesc.StructureByteStride = 0;

		device->CreateBuffer(&matBufferDesc, NULL, matrixBuffer.GetAddressOf());

		//light buffer
		D3D11_BUFFER_DESC lightBufferDesc;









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
