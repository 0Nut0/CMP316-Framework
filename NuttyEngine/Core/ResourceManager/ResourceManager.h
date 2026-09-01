#pragma once
//#include "INuttyResourceManager.h"

#include "bgfx/bgfx.h"
#include <map>
#include "PrivateInterfaces/IResourceManager.h"
#include "External/OBJL/NuttyOBJL/NuttyOBJL.h"
#include "External/entt/entt.hpp"
#include "Systems/MeshSytem/Mesh.h"
namespace Nutty 
{
	struct NuttyMeshComponent;
	struct NuttyMaterialComponent;
	struct NuttyEntity;
	class NuttyTextureLoader;
	class NuttyRendererBGFX;
	class NuttyECS;
	//custom shared pointer like class to enable ref counts for some objects that need it and allow persistence for others

	class NuttyResourceManager : public INuttyResourceManager
	{
	public:
		NuttyResourceManager(NuttyECS* _ecs, NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader);
		~NuttyResourceManager();

		void Reset();

		//loads data directly into the model/texture map
		void LoadSingleTexture(const std::string& _resourceID, const std::string& _fileLocation, bool _canBeDeleted, NuttyMaterialStage _stage) override;
		void LoadModel(const std::string& _resourceID, const std::string& _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity) override;
		void LoadPlane(const std::string& _resourceID, int rows, int columns, Nutty::NuttyEntity& _entity) override;
		void LoadCube(const std::string& _resourceID, const NuttyEntity& _entity, bool _flip) override;
		void LoadSphere(const std::string& _resourceID, NuttyEntity& _entity, bool _flip) override;
		

		void SetMaterialStage(NuttyMaterial* _material, NuttyMaterialStage _stage, bgfx::TextureHandle _texture) override;

		NuttyResource<bgfx::TextureHandle>* GetTexture(std::string& _resourceID);
		NuttyResource<NuttyMesh>* GetModel(std::string& _resourceID);
		NuttyResource<NuttyMaterial>* GetModelMaterial(std::string& _resourceID);


	private:
		//used for models
		std::map<std::string, NuttyResource<NuttyMesh>*> modelMap;
		std::map<std::string, NuttyResource<NuttyMaterial>*> materialMap;

		//used for other textures like UI textures
		std::map<std::string, NuttyResource<bgfx::TextureHandle>*> textureMap;

		//using multimap allows for multiple elements to have the same key, when accessed it will return all data associated with the key;
		std::multimap<std::string, std::string> fileLocations;


		Nutty::NuttyOBJLoader* nutty_OBJLoader;
		Nutty::NuttyTextureLoader* nutty_TextureLoader;
		Nutty::NuttyECS* ecs;

		float timeSinceLastScan;
	};
}