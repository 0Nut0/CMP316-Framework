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

	void Nutty::NuttyResourceManager::LoadTexture(char* _resourceID, NuttyMaterialComponent* _materialComp, bool _isMemoryPersistent)
	{
	}
	
	void Nutty::NuttyResourceManager::LoadModel(char* _resourceID, NuttyMeshComponent* _meshComp, bool _isMemoryPersistent)
	{
		nutty_OBJLoader->LoadModel(_resourceID);
		
		

	}

	std::shared_ptr<NuttyMesh> Nutty::NuttyResourceManager::GetTexture(char* _resourceID)
	{
		return ;
	}

	std::shared_ptr<NuttyMaterial> Nutty::NuttyResourceManager::GetModel(char* _resourceID)
	{
		return std::shared_ptr<NuttyMaterial>();
	}

	void NuttyResourceManager::ScanForUnusedAssets()
	{
		//Called by engine backend on a specific time interval, will scan the resource map for any resource pointers with a ref count of 0.
		//This means that they are only referenced by the resource map
		//so delete them

		for (auto& it : resourceMap) 
		{

		}

	}

	float NuttyResourceManager::GetLastScanTimeSeconds()
	{
		return timeSinceLastScan;
	}

}
