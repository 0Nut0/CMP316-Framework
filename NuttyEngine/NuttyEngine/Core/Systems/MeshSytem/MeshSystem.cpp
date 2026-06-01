#include "MeshSystem.h"
#include "External/entt/entt.hpp"
#include <iostream>
#include "Systems/ECS/ECS.h"
#include "Graphics/NuttyRendererD3D11/Vertex.h"
//#include "External/OBJL/OBJ_Loader.h"


Nutty::NuttyMesher::NuttyMesher(ID3D11Device* _dev, ID3D11DeviceContext* _cont)
{
	device = _dev;
	context = _cont;
	//loader = new objl::Loader();
}

Nutty::NuttyMesher::NuttyMesher()
{
}

Nutty::NuttyMesher::~NuttyMesher()
{

}

void Nutty::NuttyMesher::CreateMesh(entt::registry* _reg)
{
	//looks at mesh type and calls a function to set up directX end buffers 

	//get view of all mesh components
	//auto meshComponents = _reg->view<Nutty::MeshComponent>();

	////loop over all mesh components, get the mesh and other params and pass it on
	//for (auto& it : meshComponents) 
	//{
	//	auto* mesh = &meshComponents.get<MeshComponent>(it);
	//	switch (mesh->type)
	//	{
	//	case::Nutty::MODEL: 
	//		{
	//			std::string location = mesh->location;
	//			CreateModel(mesh, location, true);
	//		}
	//			break;
	//	case::Nutty::MeshType::CUBE:
	//		CreateCube(mesh);
	//		break;
	//	case::Nutty::MeshType::PLANE:
	//		CreatePlane(mesh);
	//		break;
	//	case ::Nutty::SPHERE:
	//		CreateSphere(mesh);
	//		break;
	//	default:
	//		break;
	//	}
}
//
//
//
//
//	//loop over the view and process mesh data with each
//	/*for (auto& it : meshComponents) 
//	{
//		std::vector<Mesh>* meshes = &_reg->try_get<MeshComponent>(it)->meshes;
//		for (int i = 0; i < meshes->size(); ++i) 
//		{
//			if (mesh) 
//			{
//				switch (mesh->type)
//				{
//				case::Nutty::MeshType::CUBE:
//					CreateCube(mesh);
//					break;
//				case::Nutty::MeshType::PLANE:
//					CreatePlane(mesh);
//					break;
//				case ::Nutty::SPHERE:
//					CreateSphere(mesh);
//					break;
//				default:
//					break;
//				}
//			
//			}
//		
//		}
//	}*/
//}
//
//void Nutty::NuttyMesher::CreateModel(MeshComponent* _meshComp, std::string _location, bool _flipV)
//{
//	//will replace with the asset manager
//	bool loaded = loader->LoadFile(_location);
//	if (loaded) 
//	{
//		std::vector<Vertex> vertices;
//		std::vector<uint32_t>indices;
//	
//
//		for (int i = 0; i < loader->LoadedMeshes.size(); ++i) 
//		{
//			//loop over each mesh
//			Mesh mesh;
//			//get the loaded mesh and transfer all its things to the engines mesh type
//			objl::Mesh loadedMesh = loader->LoadedMeshes[i];
//
//			for (int v = 0; v < loadedMesh.Vertices.size(); ++v) 
//			{
//				Vertex vert;
//				objl::Vector3 normal, position;
//				objl::Vector2 uv;
//
//				normal = loadedMesh.Vertices[v].Normal;
//				position = loadedMesh.Vertices[v].Position;
//				uv = loadedMesh.Vertices[v].TextureCoordinate;
//
//				vert.normal = DirectX::XMFLOAT3(normal.X, normal.Y, normal.Z);
//				vert.position = DirectX::XMFLOAT4(position.X, position.Y, position.Z,1.f);
//				vert.texCoord = DirectX::XMFLOAT2(uv.X, uv.Y);
//				vert.texCoord.y *= -1;
//				vertices.push_back(vert);
//
//			}
//
//			for (int k = 0; k < loadedMesh.Indices.size(); ++k) 
//			{
//				indices.push_back(loadedMesh.Indices[k]);
//			}
//
//
//			std::reverse(indices.begin(), indices.end());
//		
//			//call to texture manager to load textures
//
//			//Material mat;
//			//mat.albedo = //texture SRV
//
//
//			D3D11_BUFFER_DESC BufferDesc;
//
//			BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
//			BufferDesc.ByteWidth = sizeof(Vertex) * vertices.size();
//			BufferDesc.CPUAccessFlags = 0;
//			BufferDesc.MiscFlags = 0;
//			BufferDesc.Usage = D3D11_USAGE_DEFAULT;
//
//			D3D11_SUBRESOURCE_DATA resource;
//			resource.pSysMem = vertices.data();
//			resource.SysMemPitch = 0;
//			resource.SysMemSlicePitch = 0;
//
//			//creates new buffer inside the instance data of this Mesh
//			HRESULT HR = device->CreateBuffer(&BufferDesc, &resource, mesh.vertexBuffer.GetAddressOf());
//
//			//change bytewidth for indices
//			BufferDesc.ByteWidth = sizeof(unsigned long) * indices.size();
//
//			resource.pSysMem = indices.data();
//			resource.SysMemPitch = 0;
//			resource.SysMemSlicePitch = 0;
//
//			device->CreateBuffer(&BufferDesc, &resource, mesh.indexBuffer.GetAddressOf());
//
//
//			mesh.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
//			mesh.indexCount = indices.size();
//			mesh.vertexCount = vertices.size();
//
//
//			_meshComp->meshes.push_back(mesh);
//		}
//	
//
//	}
//	else 
//	{
//		std::cout << "UNABLE TO LOAD MODEL : " << _location << std::endl;
//	}
//	
//}
//
//
//
//
//
//void Nutty::NuttyMesher::CreateCube(MeshComponent* _comp)
//{
//	Mesh* mesh = new Mesh();
//
//	std::vector<Vertex> vertexBuffer
//	{
//		Vertex({-0.5f, -0.5f, 0.5f ,1.f}, {0.f, 0.f}, {0.f, 0.f, 1.f}),//0
//		Vertex({0.5f, -0.5f, 0.5f,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),//1
//		Vertex({0.5f, 0.5f, 0.5f ,1.f}, {1.f, 1.f }, {0.f, 0.f, 1.f}),//2
//		Vertex({- 0.5f, 0.5f, 0.5f,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),//3
//
//		Vertex({-0.5f, -0.5f, -0.5f,1.f}, {0.f, 0.f}, {0.f, 0.f, 1.f}),//0
//		Vertex({-0.5f, -0.5f, 0.5f,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),//1
//		Vertex({-0.5f, 0.5f, 0.5f ,1.f}, {1.f, 1.f }, {0.f, 0.f, 1.f}),//2
//		Vertex({-0.5f, 0.5f, -0.5f,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),//3
//
//
//		Vertex({ 0.5f,  -0.5f, -0.5f,1.f}, {0.f, 0.f}, {0.f, 0.f, 1.f}),
//		Vertex({-0.5f, -0.5f,  -0.5f,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),
//		Vertex({-0.5f, 0.5f,   -0.5f,1.f}, {1.f, 1.f }, {0.f, 0.f, 1.f}),
//		Vertex({0.5f,  0.5f,   -0.5f,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),
//
//		Vertex({0.5f, -0.5f, 0.5f ,1.f}, {0.f, 0.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, -0.5f, -0.5f,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, 0.5f,  -0.5f,1.f}, {1.f, 1.f }, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, 0.5f,  0.5f ,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),
//
//		Vertex({-0.5f,-0.5f, 0.5f ,1.f}, {0.f, 0.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, -0.5f, 0.5f ,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, -0.5f, -0.5f,1.f}, {1.f, 1.f }, {0.f, 0.f, 1.f}),
//		Vertex({-0.5f,-0.5f, -0.5f,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),
//
//		Vertex({-0.5f,0.5f, 0.5f ,1.f }, {0.f, 0.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, 0.5f, 0.5f ,1.f }, {0.f, 1.f}, {0.f, 0.f, 1.f}),
//		Vertex({0.5f, 0.5f, -0.5f,1.f }, {1.f, 1.f }, {0.f, 0.f, 1.f}),
//		Vertex({-0.5f,0.5f, -0.5f,1.f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f }),
//
//
//
//
//	};
//	std::vector<unsigned long> indexBuffer
//	{
//		 1,2,0,2,3,0,
//		 5,6,4,6,7,4,
//		 9,10,8,10,11,8,
//		 13,14,12,14,15,12,
//		 16,19,17,19,18,17,
//		 21,22,20,22,23,20
//	};
//
//	//descriptions
//	D3D11_BUFFER_DESC BufferDesc;
//
//	BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
//	BufferDesc.ByteWidth = sizeof(Vertex) * vertexBuffer.size();
//	BufferDesc.CPUAccessFlags = 0;
//	BufferDesc.MiscFlags = 0;
//	BufferDesc.Usage = D3D11_USAGE_DEFAULT;
//
//	D3D11_SUBRESOURCE_DATA resource;
//	resource.pSysMem = vertexBuffer.data();
//	resource.SysMemPitch = 0;
//	resource.SysMemSlicePitch = 0;
//
//	//creates new buffer inside the instance data of this Mesh
//	HRESULT HR = device->CreateBuffer(&BufferDesc, &resource, mesh->vertexBuffer.GetAddressOf());
//
//	//change bytewidth for indices
//	BufferDesc.ByteWidth = sizeof(unsigned long) * indexBuffer.size();
//
//	resource.pSysMem = indexBuffer.data();
//	resource.SysMemPitch = 0;
//	resource.SysMemSlicePitch = 0;
//
//	device->CreateBuffer(&BufferDesc, &resource, mesh->indexBuffer.GetAddressOf());
//
//
//	mesh->topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
//	mesh->indexCount = indexBuffer.size();
//	mesh->vertexCount = vertexBuffer.size();
//	
//	_comp->meshes.push_back(*mesh);
//
//}
//
//void Nutty::NuttyMesher::CreateSphere(MeshComponent* _comp)
//{
//	//create a sphere
//}
//
//void Nutty::NuttyMesher::CreatePlane(MeshComponent*_comp)
//{
//	//create a plane
//}
