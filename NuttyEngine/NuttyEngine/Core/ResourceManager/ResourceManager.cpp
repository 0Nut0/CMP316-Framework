#include "ResourceManager.h"
namespace Nutty
{
	Nutty::NuttyResourceManager::NuttyResourceManager()
	{
		nutty_OBJLoader = new Nutty::NuttyOBJLoader()
	}

	Nutty::NuttyResourceManager::~NuttyResourceManager()
	{
		delete nutty_OBJLoader;
	}

	void Nutty::NuttyResourceManager::LoadTexture(char* _resourceID, char* _fileLocation,bool _isMemoryPersistent)
	{
		//nutty_TextureLoader->LoadTexture(_fileLocation, 1024, 1024);
	}
	
	void Nutty::NuttyResourceManager::LoadModel(char* _resourceID, char* _fileLocation, bool _isMemoryPersistent)
	{
		nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&modelMap);

		if (modelMap.contains(_resourceID)) 
		{
			modelMap[_resourceID].canBeDeleted = _isMemoryPersistent;
		
		}
		
	}

	NuttyResourcePointer<NuttyMaterial>* Nutty::NuttyResourceManager::GetTexture(char* _resourceID)
	{
		return &textureMap[_resourceID];
	}

	NuttyResourcePointer<NuttyMesh>* Nutty::NuttyResourceManager::GetModel(char* _resourceID)
	{
		return &modelMap[_resourceID];
	}

	void NuttyResourceManager::ScanForUnusedAssets()
	{
		//Called by engine backend on a specific time interval, will scan the resource map for any resource pointers with a ref count of 0.
		//This means that they are only referenced by the resource map
		//so delete them

		for (auto& it : modelMap) 
		{
			if (it.second.refCount() <= 0 && it.second.canBeDeleted) 
			{
				textureMap.erase(it.first);
				modelMap.erase(it.first);
			}
		}

		for (auto& it : textureMap) 
		{
			if (it.second.refCount() <= 0 && it.second.canBeDeleted)
			{
				textureMap.erase(it.first);
			}
		}


	}

	float NuttyResourceManager::GetLastScanTimeSeconds()
	{
		return timeSinceLastScan;
	}

}
