#pragma once

#include "External/OBJL/OBJ_Loader.h"
#include "ResourceManager/ResourcePointer.h"
#include <map>
//#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
namespace Nutty 
{
	class Vertex;
	class NuttyRendererBGFX;

	struct NuttyMesh;
	struct NuttyMaterial;

	class NuttyOBJLoader 
	{
	public:

		NuttyOBJLoader(NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader);
		~NuttyOBJLoader();

		void Init();
		void Shutdown();
		
		void LoadModel(char* _resourceID, char* _filePath, std::map<char*, NuttyResourcePointer<NuttyMesh>>* _modelContainer);
		void LoadModelTexture(char* _resourceID, char* _filePath, std::map<char*, NuttyResourcePointer<NuttyMaterial>>* _textureContainer);

		void UnloadModel(std::string _filePath);

		/*std::vector<objl::Mesh>* GetLoadedMeshes();
		std::vector<objl::Vertex>* GetLoadedVertices();
		std::vector<uint32_t>* GetLoadedIndices();
		std::vector<objl::Material>* GetLoadedMaterials();*/

	private:
		NuttyRendererBGFX* renderer;
		NuttyTextureLoader* textureLoader;
		objl::Loader* objloader;

		std::vector<Vertex>* loadedVertices;
		std::vector<uint32_t>* loadedIndices;
	};
}