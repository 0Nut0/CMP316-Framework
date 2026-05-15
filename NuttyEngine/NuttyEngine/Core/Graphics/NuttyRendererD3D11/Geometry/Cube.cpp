//#include "Unused/Cube.h"
//#include "d3d11.h"
//
//namespace Nutty 
//{
//	Cube::Cube(ID3D11Device* device, ID3D11DeviceContext* context) 
//	{
//		//generate vertices uvs and normals for a cube and populate to instance data
//		std::vector<Vertex> vertexBuffer
//		{
//			Vertex({0.f,0.f,0.5f,1.f},{0.f,0.f},{0.f,0.f,0.f}),
//			Vertex({1.f,0.f,0.5f,1.f},{1.f,0.f},{0.f,0.f,0.f}),
//			Vertex({0.f,1.f,0.5f,1.f},{0.f,1.f},{0.f,0.f,0.f}),
//
//		};
//
//
//
//
//		std::vector<unsigned long> indexBuffer
//		{
//			0,1,2
//		};
//
//		//descriptions
//		D3D11_BUFFER_DESC BufferDesc;
//		
//		BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
//		BufferDesc.ByteWidth = sizeof(Vertex) * vertexBuffer.size();
//		BufferDesc.CPUAccessFlags =0;
//		BufferDesc.MiscFlags = 0;
//		BufferDesc.Usage = D3D11_USAGE_DEFAULT;
//
//		D3D11_SUBRESOURCE_DATA resource;
//		resource.pSysMem = vertexBuffer.data();
//		resource.SysMemPitch = 0;
//		resource.SysMemSlicePitch = 0;
//		
//		//creates new buffer inside the instance data of this Mesh
//		HRESULT HR = device->CreateBuffer(&BufferDesc, &resource, meshData.vertexBuffer.GetAddressOf());
//
//		//change bytewidth for indices
//		BufferDesc.ByteWidth = sizeof(unsigned long) * indexBuffer.size();
//
//		resource.pSysMem = indexBuffer.data();
//		resource.SysMemPitch = 0;
//		resource.SysMemSlicePitch = 0;
//
//		device->CreateBuffer(&BufferDesc, &resource, meshData.indexBuffer.GetAddressOf());
//		
//		meshData.top = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
//		meshData.indexCount = indexBuffer.size();
//		meshData.vertexCount = vertexBuffer.size();
//
//	}
//
//
//
//	InstanceData* Nutty::Cube::GetInstanceData()
//	{
//		return &meshData;
//	}
//
//}
//
//
