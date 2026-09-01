//#include "DefaultShader.h"
//#include <iostream>
//namespace Nutty 
//{
//	DefaultShader::DefaultShader(ID3D11Device* _device, ID3D11DeviceContext* _context, std::wstring _vShader, std::wstring _pShader)
//	{
//		device = _device;
//		context = _context;
//
//		//out\build\x64-debug\NuttyEngine\Shaders
//		ID3DBlob* vsShaderBuffer = LoadAndCompileShader(device, _vShader);
//		ID3DBlob* psShaderBuffer = LoadAndCompileShader(device, _pShader);
//
//
//		HRESULT compile = device->CreateVertexShader(vsShaderBuffer->GetBufferPointer(), vsShaderBuffer->GetBufferSize(), NULL, vShader.GetAddressOf());
//		
//		if (FAILED(compile)) 
//		{
//			std::cout << "Failed to compile Vertex Shader" << std::endl;
//			
//		}
//		
//		compile = device->CreatePixelShader(psShaderBuffer->GetBufferPointer(), psShaderBuffer->GetBufferSize(), NULL, pShader.GetAddressOf());
//		if (FAILED(compile))
//		{
//			std::cout << "Failed to compile Pixel Shader" << std::endl;
//
//		}
//
//
//		//create layout so the shader is aware of "what" we are passign in and in what order
//		https://learn.microsoft.com/en-us/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(DXGIFORMAT%2FDXGI_FORMAT)%3Bk(DXGI_FORMAT)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
//		D3D11_INPUT_ELEMENT_DESC layout[] =
//		{
//			//RGBA used as "Position" is a float4 for example
//			{"POSITION",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
//			{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
//			{"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0}
//
//		};
//
//		HRESULT hr = device->CreateInputLayout(layout, ARRAYSIZE(layout), vsShaderBuffer->GetBufferPointer(), vsShaderBuffer->GetBufferSize(), inputLayout.GetAddressOf());
//
//		if (FAILED(hr))
//		{
//			std::cout << "Failed to create input layout" << std::endl;
//		}
//
//
//	}
//	
//	void DefaultShader::Init()
//	{
//
//		//initialise buffers that will be used and create a sampler state for the texture sampler
//		//https://learn.microsoft.com/en-us/windows/win32/api/d3d11/ns-d3d11-d3d11_sampler_desc?devlangs=cpp&f1url=%3FappId%3DDev17IDEF1%26l%3DEN-US%26k%3Dk(D3D11%2FD3D11_SAMPLER_DESC)%3Bk(D3D11_SAMPLER_DESC)%3Bk(DevLang-C%2B%2B)%3Bk(TargetOS-Windows)%26rd%3Dtrue
//
//		
//
//
//		//matrix buffer
//		D3D11_BUFFER_DESC matBufferDesc;
//		matBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
//		matBufferDesc.ByteWidth = sizeof(MatrixBuffer);
//		matBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
//		matBufferDesc.CPUAccessFlags = D3D10_CPU_ACCESS_WRITE;
//		matBufferDesc.MiscFlags = 0;
//		matBufferDesc.StructureByteStride = 0;
//
//		HRESULT hr = device->CreateBuffer(&matBufferDesc, NULL, matrixBuffer.GetAddressOf());
//
//		std::cout << hr;
//
//		D3D11_SAMPLER_DESC samplerDesc;
//		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
//		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
//		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
//		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
//		samplerDesc.MipLODBias = 0.0f;
//		samplerDesc.MaxAnisotropy = 1;
//		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
//		samplerDesc.MinLOD = 0;
//		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
//		device->CreateSamplerState(&samplerDesc, samplerState.GetAddressOf());
//
//
//	
//
//
//
//
//
//
//
//	}
//
//	void DefaultShader::SetShaderParams(DirectX::XMMATRIX _world, DirectX::XMMATRIX _view, DirectX::XMMATRIX _projection, Light* _lightComponent , Material* _mat)
//	{
//		D3D11_MAPPED_SUBRESOURCE mappedResource;
//		MatrixBuffer* matPtr;
//		context->Map(*matrixBuffer.GetAddressOf(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
//
//		
//
//		matPtr = (MatrixBuffer*)mappedResource.pData;
//		
//		matPtr->world =DirectX::XMMatrixTranspose( _world);
//		matPtr->view = DirectX::XMMatrixTranspose(_view);
//		matPtr->projection = DirectX::XMMatrixTranspose(_projection);
//
//		context->VSSetConstantBuffers(0, 1, matrixBuffer.GetAddressOf());
//		context->Unmap(*matrixBuffer.GetAddressOf(), 0);
//
//		//set params to pass to the shaders
//		
//		//set this objects material in the shader
//
//
//	}
//
//	void DefaultShader::sendMeshData(Mesh* _data)
//	{
//		unsigned int stride = sizeof(Vertex) ;
//		unsigned int offset = 0;
//
//		context->IASetVertexBuffers(0, 1, _data->vertexBuffer.GetAddressOf(), &stride, &offset);
//		context->IASetIndexBuffer(*_data->indexBuffer.GetAddressOf(), DXGI_FORMAT_R32_UINT, 0);
//		context->IASetPrimitiveTopology(_data->topology);
//
//	}
//
//	void DefaultShader::render(int _indexCount)
//	{
//		//sets Pipeline states for the current render pass before present is called
//		context->IASetInputLayout(*inputLayout.GetAddressOf());
//
//		context->VSSetShader(*vShader.GetAddressOf(), NULL, 0);
//		context->PSSetShader(*pShader.GetAddressOf(), NULL, 0);
//
//		context->DrawIndexed(_indexCount, 0, 0);
//	}
//
//
//}
