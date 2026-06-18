#include "ResourceManager.h"
#include "Systems/ECS/ECS.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Components/ResourceInfoComponent.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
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

	void Nutty::NuttyResourceManager::LoadSingleTexture(const char* _resourceID, const char* _fileLocation,bool _canBeDeleted, Nutty::NuttyEntity& _entity)
	{

		*textureMap[_resourceID]->GetPtr() = nutty_TextureLoader->LoadTexture(_fileLocation, 1024, 1024);

		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;


	}
	
	void Nutty::NuttyResourceManager::LoadModel(const char* _resourceID, const char* _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity)
	{
		nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&modelMap);
		nutty_OBJLoader->LoadModelTexture(_resourceID, &materialMap);

		
		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;

	}

	void Nutty::NuttyResourceManager::LoadPlane(const char* _resourceID, int rows, int columns, NuttyEntity& _entity) 
	{
		nutty_OBJLoader->LoadPlane(_resourceID, rows, columns, &modelMap);

		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;

		
	}

	NuttyResource<bgfx::TextureHandle>* NuttyResourceManager::GetTexture(const char* _resourceID)
	{
		if (textureMap.contains(_resourceID)) 
		{
			//textureMap[_resourceID]->StepUp();
		}
		return textureMap[_resourceID];
	}

	NuttyResource<NuttyMesh>* NuttyResourceManager::GetModel(const char* _resourceID)
	{
		if (modelMap.contains(_resourceID))
		{
			//modelMap[_resourceID]->StepUp();
		}
		return modelMap[_resourceID];
	}

	NuttyResource<NuttyMaterial>* NuttyResourceManager::GetModelMaterial(const char* _resourceID)
	{
		if (materialMap.contains(_resourceID))
		{
			//materialMap[_resourceID]->StepUp();
		}
		return materialMap[_resourceID];
	}
}
