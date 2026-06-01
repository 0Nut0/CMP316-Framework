#include "ResourceManager.h"
#include "Systems/ECS/ECS.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Components/ResourceInfoComponent.h"
namespace Nutty
{
	Nutty::NuttyResourceManager::NuttyResourceManager(NuttyECS* _ecs, NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader)
	{
		nutty_OBJLoader = new Nutty::NuttyOBJLoader(_renderer, _textureLoader);
		nutty_TextureLoader = _textureLoader;
		ecs = _ecs;

	}

	Nutty::NuttyResourceManager::~NuttyResourceManager()
	{
		delete nutty_OBJLoader;
	}

	void Nutty::NuttyResourceManager::LoadSingleTexture(const char* _resourceID, const char* _fileLocation,bool _canBeDeleted,Nutty::NuttyEntity& _entity)
	{

		*textureMap[_resourceID]->GetPtr() = nutty_TextureLoader->LoadTexture(_fileLocation, 1024, 1024);

		if (!fileLocations.contains(_resourceID)) 
		{
			fileLocations.insert(std::pair<const char*,const char*>(_resourceID, _fileLocation));
		}


	}
	
	void Nutty::NuttyResourceManager::LoadModel(const char* _resourceID, const char* _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity)
	{
		nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&modelMap);
		nutty_OBJLoader->LoadModelTexture(_resourceID, &materialMap);

		
		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;
		info->resourceSize = sizeof(*modelMap[_resourceID]->GetPtr());


		if (!fileLocations.contains(_resourceID))
		{
			fileLocations.insert(std::pair<const char*,const char*>(_resourceID, _fileLocation));
		}


	}

	NuttyResource<bgfx::TextureHandle>* NuttyResourceManager::GetTexture(const char* _resourceID)
	{
		if (textureMap.contains(_resourceID)) 
		{
			textureMap[_resourceID]->StepUp();
		}
		return textureMap[_resourceID];
	}

	NuttyResource<NuttyMesh>* NuttyResourceManager::GetModel(const char* _resourceID)
	{
		if (modelMap.contains(_resourceID))
		{
			modelMap[_resourceID]->StepUp();
		}
		return modelMap[_resourceID];
	}

	NuttyResource<NuttyMaterial>* NuttyResourceManager::GetModelMaterial(const char* _resourceID)
	{
		if (materialMap.contains(_resourceID))
		{
			materialMap[_resourceID]->StepUp();
		}
		return materialMap[_resourceID];
	}

	void NuttyResourceManager::OnEntityDestroy(entt::entity entity, entt::registry* _reg)
	{
		//called when any entity is destroyed, attempt to get resource info component, and step the ref count down of the resource with the stored ID

		NuttyResourceInfoComponent* info = _reg->try_get<NuttyResourceInfoComponent>(entity);

		if (modelMap.contains(info->resourceID)) 
		{
			modelMap[info->resourceID]->StepDown();
		}

		if (textureMap.contains(info->resourceID)) 
		{
			textureMap[info->resourceID]->StepDown();
		}

	}



	void NuttyResourceManager::ScanForUnusedAssets()
	{
		//Called by engine backend on a specific time interval, will scan the resource map for any resource  with a ref count of 0.
		//This means that they are only referenced by the resource map
		//so delete them

		for (auto& it : modelMap) 
		{
			if (it.second->refCount() <= 0) 
			{
				delete materialMap[it.first];
				delete modelMap[it.first];
				materialMap.erase(it.first);
				modelMap.erase(it.first);
			}
		}



		for (auto& it : textureMap) 
		{
			if (it.second->refCount() <= 0)
			{
				delete textureMap[it.first];
				textureMap.erase(it.first);
			}
		}


	}

	float NuttyResourceManager::GetLastScanTimeSeconds()
	{
		return timeSinceLastScan;
	}

}
