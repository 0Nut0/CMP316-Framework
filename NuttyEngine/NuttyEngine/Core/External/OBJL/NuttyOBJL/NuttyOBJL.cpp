#include "NuttyOBJL.h"
#include "Systems/MeshSytem/Mesh.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
namespace Nutty 
{
	Nutty::NuttyOBJLoader::NuttyOBJLoader(NuttyRendererBGFX* _renderer)
	{
		objloader = new objl::Loader();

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

	void Nutty::NuttyOBJLoader::LoadModel(char* _resourceID ,char* _filePath, std::map<char*, NuttyResourcePointer<NuttyMesh>*>* _modelContainer)
	{
		//load model
		bool loaded = objloader->LoadFile(_filePath);

		if (!loaded) 
		{
			//call to logger to assert
		}

		//remember to flip v in UV and also reverse indices

		size_t size = 0;
		std::vector<uint32_t>* indices = &objloader->LoadedIndices;
		std::vector<objl::Vertex>* vertices = &objloader->LoadedVertices;
		std::vector<Vertex>* newVertices;

		size = sizeof(*indices);
		const bgfx::Memory* indexbuffer = bgfx::alloc(size);
		std::memcpy(indexbuffer->data, indices->data(), size);



		for (size_t i = 0; i < vertices->size(); ++i)
		{
			Vertex v;
			objl::Vertex oV;


			v.position = glm::vec3(oV.Position.X, oV.Position.Y, oV.Position.Z);
			v.normal = glm::vec3(oV.Normal.X, oV.Normal.Y, oV.Normal.Z);
			v.UV = glm::vec2(oV.TextureCoordinate.X, oV.TextureCoordinate.Y * -1.f);

			newVertices->push_back(v);
		}


		size = sizeof(newVertices);
		const bgfx::Memory* vertexbuffer = bgfx::alloc(size);
		std::memcpy(vertexbuffer->data, newVertices->data(), size);

	
		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexbuffer);
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexbuffer,*renderer->GetVertexLayout());

	}

	void NuttyOBJLoader::LoadModelTexture(char* _resourceID, char* _filePath, std::map<char*, NuttyResourcePointer<NuttyMaterial>*>* _textureContainer)
	{
		//use stb to load texture, make a seperate stb class so resource manager can also use it for non model textures.
	}


	void Nutty::NuttyOBJLoader::UnloadModel(std::string _filePath)
	{
		//might not need
	}

	//std::vector<objl::Mesh>* NuttyOBJLoader::GetLoadedMeshes()
	//{
	//	return loadedMeshes;
	//}

	//std::vector<objl::Vertex>* NuttyOBJLoader::GetLoadedVertices()
	//{
	//	return loadedVertices;
	//}

	//std::vector<uint32_t>* NuttyOBJLoader::GetLoadedIndices()
	//{
	//	return loadedIndices;
	//}

	//std::vector<objl::Material>* NuttyOBJLoader::GetLoadedMaterials()
	//{
	//	return loadedMaterials;
	//}

}
