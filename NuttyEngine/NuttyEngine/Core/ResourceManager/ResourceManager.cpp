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

	void Nutty::NuttyResourceManager::LoadTexture(char* _resourceID, NuttyMaterialComponent* _materialComp)
	{
	}
	
	void Nutty::NuttyResourceManager::LoadModel(char* _resourceID, NuttyMeshComponent* _meshComp)
	{
		nutty_OBJLoader->LoadModel(_resourceID);
		
		

	}

	std::shared_ptr<NuttyMesh> Nutty::NuttyResourceManager::GetTexture(char* _resourceID)
	{
		return std::shared_ptr<NuttyMesh>();
	}

	std::shared_ptr<NuttyMaterial> Nutty::NuttyResourceManager::GetModel(char* _resourceID)
	{
		return std::shared_ptr<NuttyMaterial>();
	}

}
