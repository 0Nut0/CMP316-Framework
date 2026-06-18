#pragma once

#include "External/OBJL/OBJ_Loader.h"
#include "ResourceManager/ResourcePointer.h"
#include <map>
//#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"

namespace Nutty 
{
	class Vertex;
	class NuttyRendererBGFX;

	struct NuttyMesh;
	struct NuttyMaterial;
	class NuttyTextureLoader;
	class NuttyOBJLoader 
	{
	public:

		NuttyOBJLoader(NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader);
		~NuttyOBJLoader();

		void Init();
		void Shutdown();
		
		void LoadModel(const char* _resourceID, const char* _filePath, std::map<const char*, NuttyResource<NuttyMesh>*>* _modelContainer);
		void LoadModelTexture(const char* _resourceID, std::map<const char*, NuttyResource<NuttyMaterial>*>* _textureContainer);
	
		void LoadPlane(const char* _resourceID,int _rows, int _columns, std::map<const char*, NuttyResource<NuttyMesh>*>* _modelContainer);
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