#pragma once

#include "External/OBJL/OBJ_Loader.h"
#include "ResourceManager/ResourcePointer.h"
#include <map>
//#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"

namespace Nutty 
{
	struct Vertex;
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
		
		void LoadModel(const std::string& _resourceID, const  std::string& _filePath, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer);
		void LoadModelTexture(const std::string& _resourceID, std::map<std::string, NuttyResource<NuttyMaterial>*>* _textureContainer);
	
		void LoadPlane(const std::string& _resourceID,int _rows, int _columns, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer);
		void LoadCube(const std::string& _resourceID,std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer,bool _flip);
		void LoadSphere(const std::string& _resourceID,std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer,bool _flip);
		
		/*std::vector<objl::Mesh>* GetLoadedMeshes();
		std::vector<objl::Vertex>* GetLoadedVertices();
		std::vector<uint32_t>* GetLoadedIndices();
		std::vector<objl::Material>* GetLoadedMaterials();*/


	private:
		
		void GenerateBoundingVolume(std::vector<Vertex>& _vertices, NuttyMesh* _mesh);
		
		NuttyRendererBGFX* renderer;
		NuttyTextureLoader* textureLoader;
		objl::Loader* objloader;

		std::vector<Vertex>* loadedVertices;
		std::vector<uint32_t>* loadedIndices;
	};
}