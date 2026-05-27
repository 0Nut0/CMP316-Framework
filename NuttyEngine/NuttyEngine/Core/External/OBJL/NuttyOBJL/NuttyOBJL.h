#pragma once

#include "External/OBJL/OBJ_Loader.h"

namespace Nutty 
{
	class NuttyOBJLoader 
	{
	public:

		NuttyOBJLoader();
		~NuttyOBJLoader();

		void Init();
		void Shutdown();
		
		void LoadModel(std::string _filePath);
		void UnloadModel(std::string _filePath);

		std::vector<objl::Mesh>* GetLoadedMeshes();
		std::vector<objl::Vertex>* GetLoadedVertices();
		std::vector<uint32_t>* GetLoadedIndices();
		std::vector<objl::Material>* GetLoadedMaterials();

	private:
		objl::Loader* objloader;

		std::vector<objl::Mesh>* loadedMeshes;
		std::vector<objl::Vertex>* loadedVertices;
		std::vector<uint32_t>* loadedIndices;
		std::vector<objl::Material>* loadedMaterials;
	};
}