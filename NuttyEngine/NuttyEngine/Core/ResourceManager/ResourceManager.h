#pragma once
//#include "INuttyResourceManager.h"

#include "bgfx/bgfx.h"
#include <map>
#include "External/OBJL/OBJ_Loader.h"
#include "Systems/MeshSytem/Mesh.h"
#include "External/OBJL/NuttyOBJL/NuttyOBJL.h"
#include "ResourcePointer.h"
namespace Nutty 
{
	struct NuttyMeshComponent;
	struct NuttyMaterialComponent;





	//custome shared pointer like class to enable ref counts for some objects that need it and allow persistence for others



	class NuttyResourceManager 
	{
	public:
		NuttyResourceManager();
		~NuttyResourceManager();

		//loads data directly into the model/texture map
		void LoadTexture(char* _resourceID, char* _fileLocation, NuttyMaterialComponent* _materialComp,bool _isMemoryPersistent);
		void LoadModel(char* _resourceID, char* _fileLocation, NuttyMeshComponent* _meshComp, bool _isMemoryPersistent);

		NuttyResourcePointer<NuttyMaterial>* GetTexture(char* _resourceID);
		NuttyResourcePointer<NuttyMesh>* GetModel(char* _resourceID);

		void ScanForUnusedAssets();
		float GetLastScanTimeSeconds();

	private:
		std::map<char*, NuttyResourcePointer<NuttyMesh>*> modelMap;
		std::map<char*, NuttyResourcePointer<NuttyMaterial>*> textureMap;

		Nutty::NuttyOBJLoader* nutty_OBJLoader;
		float timeSinceLastScan;
	};
}