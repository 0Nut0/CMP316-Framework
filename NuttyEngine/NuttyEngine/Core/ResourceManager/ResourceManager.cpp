#include "ResourceManager.h"
namespace Nutty
{
	Nutty::NuttyResourceManager::NuttyResourceManager()
	{
		nutty_OBJLoader = new Nutty::NuttyOBJLoader();
	}

	Nutty::NuttyResourceManager::~NuttyResourceManager()
	{
		delete nutty_OBJLoader;
	}

	void Nutty::NuttyResourceManager::LoadTexture(char* _resourceID, char* _fileLocation, NuttyMaterialComponent* _materialComp, bool _isMemoryPersistent)
	{
	}
	
	void Nutty::NuttyResourceManager::LoadModel(char* _resourceID, char* _fileLocation, NuttyMeshComponent* _meshComp, bool _isMemoryPersistent)
	{
		nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&resourceMap);
		
	}

	NuttyResourcePointer<NuttyMaterial>* Nutty::NuttyResourceManager::GetTexture(char* _resourceID)
	{
		return resourceMap[_resourceID].second;
	}

	NuttyResourcePointer<NuttyMesh>* Nutty::NuttyResourceManager::GetModel(char* _resourceID)
	{
		return resourceMap[_resourceID].first;
	}

	void NuttyResourceManager::ScanForUnusedAssets()
	{
		//Called by engine backend on a specific time interval, will scan the resource map for any resource pointers with a ref count of 0.
		//This means that they are only referenced by the resource map
		//so delete them

		for (auto& it : resourceMap) 
		{
			if (it.second.first->refCount() <= 0 && it.second.first->canBeDeleted) 
			{
				resourceMap.erase(it.first);
			}
		}

	}

	float NuttyResourceManager::GetLastScanTimeSeconds()
	{
		return timeSinceLastScan;
	}

}
