#include "NuttyOBJL.h"
#include "Systems/MeshSytem/Mesh.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"

namespace Nutty 
{
	Nutty::NuttyOBJLoader::NuttyOBJLoader(NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader)
	{
		objloader = new objl::Loader();
		textureLoader = _textureLoader;
		renderer = _renderer;
	}

	Nutty::NuttyOBJLoader::~NuttyOBJLoader()
	{
	}
	
	void Nutty::NuttyOBJLoader::Init() 
	{
		//call to logger
	}

	void Nutty::NuttyOBJLoader::Shutdown() 
	{
		//call to logger
	}

	void Nutty::NuttyOBJLoader::LoadModel(const char* _resourceID , const char* _filePath, std::map<const char*, NuttyResource<NuttyMesh>*>* _modelContainer)
	{
		if (_modelContainer->contains(_resourceID)) 
		{
			//call to logger
			return;
		}
		//load model

		std::string filepath = _filePath;
		bool loaded = objloader->LoadFile(filepath);

		if (!loaded) 
		{
			//call to logger to assert
			return;
		}

		//remember to flip v in UV and also reverse indices

		uint32_t size = 0;
		std::vector<uint32_t>* indices = &objloader->LoadedIndices;
		std::vector<objl::Vertex>* vertices = &objloader->LoadedVertices;
		std::vector<Vertex> newVertices;

		//std::reverse(indices->begin(), indices->end());

		size = sizeof(uint32_t) * indices->size();
		const bgfx::Memory* indexbuffer = bgfx::alloc(size);
		std::memcpy(indexbuffer->data, indices->data(), size);



		for (size_t i = 0; i < vertices->size(); i++)
		{
			Vertex v;
			objl::Vertex oV = vertices->at(i);
		
			v.position = glm::vec3(oV.Position.X, oV.Position.Y, oV.Position.Z);
			v.normal = glm::vec3(oV.Normal.X, oV.Normal.Y, oV.Normal.Z);
			v.UV = glm::vec2(oV.TextureCoordinate.X,  1.f - oV.TextureCoordinate.Y);

			newVertices.push_back(v);
		}


		size = sizeof(Vertex) * newVertices.size();
		const bgfx::Memory* vertexbuffer = bgfx::alloc(size);
		std::memcpy(vertexbuffer->data, newVertices.data(), size);

	
		_modelContainer->insert(std::pair<const char*, NuttyResource<NuttyMesh>*>(_resourceID, new NuttyResource<NuttyMesh>()));

		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexbuffer, BGFX_BUFFER_INDEX32);
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexbuffer,*renderer->GetVertexLayout());

		
	}

	void NuttyOBJLoader::LoadModelTexture(const char* _resourceID,std::map<const char*, NuttyResource<NuttyMaterial>*>* _textureContainer)
	{
		if (_textureContainer->contains(_resourceID)) 
		{
			//call to log to make aware of attempt at creating a duped asset
			return; 
		}

		objl::Material objlMaterial = objloader->LoadedMaterials.at(0);

		bgfx::TextureHandle albedoTexture = textureLoader->LoadTexture(objlMaterial.map_Kd.c_str(), 1024, 1024);

		bgfx::TextureHandle bumpTexture = textureLoader->LoadTexture(objlMaterial.map_bump.c_str(), 1024, 1024);
		
		bgfx::TextureHandle specularTexture = textureLoader->LoadTexture(objlMaterial.map_Ns.c_str(), 1024, 1024);
		
		bgfx::TextureHandle occlusionTexture = textureLoader->LoadTexture(objlMaterial.map_Ka.c_str(), 1024, 1024);
		
		bgfx::TextureHandle roughnessTexture = textureLoader->LoadTexture(objlMaterial.map_Ks.c_str(), 1024, 1024);

		_textureContainer->insert(std::pair<const char*, NuttyResource<NuttyMaterial>*>(_resourceID, new NuttyResource<NuttyMaterial>()));

		_textureContainer->at(_resourceID)->GetPtr()->albedo = albedoTexture;
		_textureContainer->at(_resourceID)->GetPtr()->normal = bumpTexture;
		_textureContainer->at(_resourceID)->GetPtr()->reflection = specularTexture;
		_textureContainer->at(_resourceID)->GetPtr()->occlusion = occlusionTexture;
		_textureContainer->at(_resourceID)->GetPtr()->roughness = roughnessTexture;
	
	}






}
