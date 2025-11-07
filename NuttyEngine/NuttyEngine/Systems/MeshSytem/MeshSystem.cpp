#include "MeshSystem.h"
#include "entt/entt.hpp"
#include <iostream>
#include "ECS.h"
#include "Vertex.h"
Nutty::NuttyMesher::NuttyMesher(ID3D11Device* _dev, ID3D11DeviceContext* _cont)
{
	device = _dev;
	context = _cont;
}

Nutty::NuttyMesher::~NuttyMesher()
{

}

void Nutty::NuttyMesher::CreateMesh(entt::registry* _reg)
{
	//looks at mesh type and calls a function to set up directX end buffers 

	//get view of all mesh components
	auto meshComponents = _reg->view<Nutty::MeshComponent>();

	//loop over the view and process mesh data with each
	for (auto& it : meshComponents) 
	{
		auto* mesh = _reg->try_get<Nutty::MeshComponent>(it);
		auto ent = _reg->try_get<Nutty::NuttyEntity>(it);
		if (mesh) 
		{
			ID3D11Buffer& vBuffer = *mesh->vertexBuffer.Get();
			ID3D11Buffer& iBuffer = *mesh->indexBuffer.Get();

			switch (mesh->type)
			{
			case::Nutty::MeshType::CUBE:
				CreateCube(&vBuffer, &vBuffer);
				break;
			case::Nutty::MeshType::PLANE:
				CreatePlane(&vBuffer, &iBuffer);
				break;
			case ::Nutty::SPHERE:
				CreateSphere(&vBuffer, &iBuffer);
				break;
			default:
				if (ent)
					std::cout << "Mesh Type not defined for :  " << ent->_name << " entity handle : " << static_cast<uint32_t>(ent->ent);
				break;
			}
			
		}
		else if (ent)
		{
			std::cout << "Mesh Component not created for :  " << ent->_name << " entity handle : " << static_cast<uint32_t>(ent->ent);

		}
	}
}

void Nutty::NuttyMesher::CreateModel(entt::registry* _reg, wchar_t* _location)
{
	//will come back to this later

}





void Nutty::NuttyMesher::CreateCube(MeshComponent _comp)
{
	//create a cube
	std::vector<Vertex> vertexBuffer
	{
		Vertex({0.f,0.f,0.5f,1.f},{0.f,0.f},{0.f,0.f,0.f}),
		Vertex({1.f,0.f,0.5f,1.f},{1.f,0.f},{0.f,0.f,0.f}),
		Vertex({0.f,1.f,0.5f,1.f},{0.f,1.f},{0.f,0.f,0.f}),

	};




	std::vector<unsigned long> indexBuffer
	{
		0,1,2
	};

	//descriptions
	D3D11_BUFFER_DESC BufferDesc;

	BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	BufferDesc.ByteWidth = sizeof(Vertex) * vertexBuffer.size();
	BufferDesc.CPUAccessFlags = 0;
	BufferDesc.MiscFlags = 0;
	BufferDesc.Usage = D3D11_USAGE_DEFAULT;

	D3D11_SUBRESOURCE_DATA resource;
	resource.pSysMem = vertexBuffer.data();
	resource.SysMemPitch = 0;
	resource.SysMemSlicePitch = 0;

	//creates new buffer inside the instance data of this Mesh
	HRESULT HR = device->CreateBuffer(&BufferDesc, &resource, &_comp.vertexBuffer);

	//change bytewidth for indices
	BufferDesc.ByteWidth = sizeof(unsigned long) * indexBuffer.size();

	resource.pSysMem = indexBuffer.data();
	resource.SysMemPitch = 0;
	resource.SysMemSlicePitch = 0;

	device->CreateBuffer(&BufferDesc, &resource, &_comp.indexBuffer);


	_comp.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	_comp.indexCount = indexBuffer.size();
	_comp.vertexCount = vertexBuffer.size();
	

}

void Nutty::NuttyMesher::CreateSphere(MeshComponent _comp)
{
	//create a sphere
}

void Nutty::NuttyMesher::CreatePlane(MeshComponent _comp)
{
	//create a plane
}
