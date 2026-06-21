#include "ResourceManager.h"
#include "Systems/ECS/ECS.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Components/ResourceInfoComponent.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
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

	void Nutty::NuttyResourceManager::LoadSingleTexture(const std::string& _resourceID, const std::string& _fileLocation,bool _canBeDeleted, NuttyMaterialStage _stage)
	{
	/*	if (!textureMap.contains(_resourceID))
		{
			textureMap.insert(std::pair<std::string, NuttyResource<bgfx::TextureHandle>*>(_resourceID, new NuttyResource<bgfx::TextureHandle>()));
		}
		*textureMap[_resourceID]->GetPtr() = nutty_TextureLoader->LoadTexture(_fileLocation, 1024, 1024);*/

		//create material instance and place at the resourceID
		if (!materialMap.contains(_resourceID))
		{
			materialMap.insert(std::pair<std::string, NuttyResource<NuttyMaterial>*>(_resourceID, new NuttyResource<NuttyMaterial>()));
		}

		NuttyMaterial* mat = materialMap[_resourceID]->GetPtr();
		bgfx::TextureHandle tex = nutty_TextureLoader->LoadTexture(_fileLocation, 1024, 1024);
		switch (_stage)
		{
		case NuttyMaterialStage::ALBEDO://albedo
			mat->albedo = tex;
			break;
		case NuttyMaterialStage::NORMAL://normal
			mat->normal = tex;
			break;
		case NuttyMaterialStage::RELFECTION://reflection
			mat->reflection = tex;
			break;
		case NuttyMaterialStage::ROUGHNESS://roughness
			mat->roughness = tex;
			break;
		case NuttyMaterialStage::OCCLUSION://occlusion
			mat->occlusion = tex;
			break;
		}


	}
	
	void Nutty::NuttyResourceManager::LoadModel(const std::string& _resourceID, const std::string& _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity)
	{
		nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&modelMap);
		nutty_OBJLoader->LoadModelTexture(_resourceID, &materialMap);

		
		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;

	}

	void Nutty::NuttyResourceManager::LoadPlane(const std::string& _resourceID, int rows, int columns, NuttyEntity& _entity)
	{
		nutty_OBJLoader->LoadPlane(_resourceID, rows, columns, &modelMap);

		NuttyResourceInfoComponent* info = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);

		info->resourceID = _resourceID;

		
	}


	NuttyResource<bgfx::TextureHandle>* NuttyResourceManager::GetTexture(std::string& _resourceID)
	{
		if (textureMap.contains(_resourceID)) 
		{
			//textureMap[_resourceID]->StepUp();
		}
		return textureMap[_resourceID];
	}

	NuttyResource<NuttyMesh>* NuttyResourceManager::GetModel(std::string& _resourceID)
	{
		if (modelMap.contains(_resourceID))
		{
			//modelMap[_resourceID]->StepUp();
		}
		return modelMap[_resourceID];
	}

	NuttyResource<NuttyMaterial>* NuttyResourceManager::GetModelMaterial(std::string& _resourceID)
	{
		if (materialMap.contains(_resourceID))
		{
			//materialMap[_resourceID]->StepUp();
		}
		return materialMap[_resourceID];
	}
}
