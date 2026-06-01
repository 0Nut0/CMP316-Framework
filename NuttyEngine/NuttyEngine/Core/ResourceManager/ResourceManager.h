#pragma once
//#include "INuttyResourceManager.h"

#include "bgfx/bgfx.h"
#include <map>
//#include "External/OBJL/OBJ_Loader.h"
#include "Systems/MeshSytem/Mesh.h"
#include "External/OBJL/NuttyOBJL/NuttyOBJL.h"
//#include "ResourcePointer.h"
#include "External/entt/entt.hpp"
#include "PrivateInterfaces/IResourceManager.h"
namespace Nutty 
{
	struct NuttyMeshComponent;
	struct NuttyMaterialComponent;
	struct NuttyEntity;
	class NuttyTextureLoader;
	class NuttyRendererBGFX;
	class NuttyECS;
	//custome shared pointer like class to enable ref counts for some objects that need it and allow persistence for others

	class NuttyResourceManager : public INuttyResourceManager
	{
	public:
		NuttyResourceManager(NuttyECS* _ecs, NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader);
		~NuttyResourceManager();

		//loads data directly into the model/texture map
		void LoadSingleTexture(char* _resourceID, char* _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity) override;
		void LoadModel(char* _resourceID, char* _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity) override;

		NuttyResource<bgfx::TextureHandle>* GetTexture(char* _resourceID);
		NuttyResource<NuttyMesh>* GetModel(char*_resourceID);
		NuttyResource<NuttyMaterial>* GetModelMaterial(char* _resourceID);

		void OnEntityDestroy(entt::entity entity, entt::registry* _reg);

		void ScanForUnusedAssets();
		float GetLastScanTimeSeconds();

	private:
		//used for models
		std::map<char*, NuttyResource<NuttyMesh>*> modelMap;
		std::map<char*, NuttyResource<NuttyMaterial>*> materialMap;

		//used for other textures like UI textures
		std::map<char*, NuttyResource<bgfx::TextureHandle>*> textureMap;

		//using multimap allows for multiple elements to have the same key, when accessed it will return all data associated with the key;
		std::multimap<char*, char*> fileLocations;


		Nutty::NuttyOBJLoader* nutty_OBJLoader;
		Nutty::NuttyTextureLoader* nutty_TextureLoader;
		Nutty::NuttyECS* ecs;

		float timeSinceLastScan;
	};
}