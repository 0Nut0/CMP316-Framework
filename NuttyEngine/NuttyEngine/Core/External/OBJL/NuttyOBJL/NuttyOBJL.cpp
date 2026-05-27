#include "NuttyOBJL.h"
namespace Nutty 
{
	Nutty::NuttyOBJLoader::NuttyOBJLoader()
	{
		objloader = new objl::Loader();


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

	void Nutty::NuttyOBJLoader::LoadModel(std::string _filePath)
	{
		//load model
		bool loaded = objloader->LoadFile(_filePath);

		if (!loaded) 
		{
			//call to logger to assert
		}

		//remember to flip v in UV and also reverse indices

		//will need to convert to glm types from objl types.
		loadedMeshes = &objloader->LoadedMeshes;
	
		loadedVertices = &objloader->LoadedVertices;

		for (auto& it : *loadedVertices) 
		{
			it.TextureCoordinate.Y *= -1;
		}

		loadedIndices = &objloader->LoadedIndices;
		std::reverse(loadedIndices->begin(), loadedIndices->end());

		loadedMaterials = &objloader->LoadedMaterials;



	}

	void Nutty::NuttyOBJLoader::UnloadModel(std::string _filePath)
	{
		//disconect vector pointers to objl vectors for loaded model
		loadedMeshes = nullptr;
		loadedVertices = nullptr;
		loadedIndices = nullptr;
		loadedMaterials = nullptr;
	}

	std::vector<objl::Mesh>* NuttyOBJLoader::GetLoadedMeshes()
	{
		return loadedMeshes;
	}

	std::vector<objl::Vertex>* NuttyOBJLoader::GetLoadedVertices()
	{
		return loadedVertices;
	}

	std::vector<uint32_t>* NuttyOBJLoader::GetLoadedIndices()
	{
		return loadedIndices;
	}

	std::vector<objl::Material>* NuttyOBJLoader::GetLoadedMaterials()
	{
		return loadedMaterials;
	}

}
