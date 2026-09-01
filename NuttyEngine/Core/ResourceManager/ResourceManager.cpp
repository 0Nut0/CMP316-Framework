#include "ResourceManager.h"
#include "Systems/ECS/NuttyECS.h"
#include "Systems/ECS/NuttyEntity.h"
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

	void NuttyResourceManager::Reset() 
	{
		for (auto& it : textureMap) 
		{
			delete it.second;
		}
		for (auto& it : modelMap) 
		{
			delete it.second;
		}
		for (auto& it : materialMap) 
		{
			delete it.second;
		}

		textureMap.clear();
		modelMap.clear();
		materialMap.clear();

	}

	void Nutty::NuttyResourceManager::LoadSingleTexture(const std::string& _resourceID, const std::string& _fileLocation,bool _canBeDeleted, NuttyMaterialStage _stage)
	{
		
		if (!materialMap.contains(_resourceID))
		{
			materialMap.insert(std::pair<std::string, NuttyResource<NuttyMaterial>*>(_resourceID, new NuttyResource<NuttyMaterial>()));
		}

		NuttyMaterial* mat = materialMap[_resourceID]->GetPtr();
		bgfx::TextureHandle tex = nutty_TextureLoader->LoadTexture(_fileLocation, 4068, 4068);

		SetMaterialStage(mat, _stage, tex);
		

	}
	
	void Nutty::NuttyResourceManager::LoadModel(const std::string& _resourceID, const std::string& _fileLocation, bool _canBeDeleted, Nutty::NuttyEntity& _entity)
	{
		NuttyResourceInfoComponent* resourceComponent = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		if (resourceComponent)
		{
			resourceComponent->resourceID = _resourceID;
		}

		if (!modelMap.contains(_resourceID))
		{
			nutty_OBJLoader->LoadModel(_resourceID,_fileLocation,&modelMap);
		}
		if (!materialMap.contains(_resourceID)) 
		{
			nutty_OBJLoader->LoadModelTexture(_resourceID, &materialMap);
		}
	}

	void Nutty::NuttyResourceManager::LoadPlane(const std::string& _resourceID, int rows, int columns, NuttyEntity& _entity)
	{
		NuttyResourceInfoComponent* resourceComponent = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		if (resourceComponent) 
		{
			resourceComponent->resourceID = _resourceID;
		}
		
		if (!modelMap.contains(_resourceID)) 
		{
			nutty_OBJLoader->LoadPlane(_resourceID, rows, columns, &modelMap);
		}
	}

	void NuttyResourceManager::LoadCube(const std::string& _resourceID, const NuttyEntity& _entity, bool _flip)
	{
		NuttyResourceInfoComponent* resourceComponent = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		if (resourceComponent)
		{
			resourceComponent->resourceID = _resourceID;
		}

		if (!modelMap.contains(_resourceID))
		{
			nutty_OBJLoader->LoadCube(_resourceID, &modelMap, _flip);
		}
	}

	void NuttyResourceManager::LoadSphere(const std::string& _resourceID, NuttyEntity& _entity, bool _flip)
	{
		NuttyResourceInfoComponent* resourceComponent = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		if (resourceComponent)
		{
			resourceComponent->resourceID = _resourceID;
		}

		if (!modelMap.contains(_resourceID))
		{
			nutty_OBJLoader->LoadSphere(_resourceID, &modelMap, _flip);
		}
	}


	void NuttyResourceManager::SetMaterialStage(NuttyMaterial* _material, NuttyMaterialStage _stage , bgfx::TextureHandle _texture)
	{
		switch (_stage)
		{
		case NuttyMaterialStage::ALBEDO:
			_material->albedo = _texture;
			break;
		case NuttyMaterialStage::NORMAL:
			_material->normal = _texture;
			break;
		case NuttyMaterialStage::RELFECTION:
			_material->reflection = _texture;
			break;
		case NuttyMaterialStage::ROUGHNESS:
			_material->roughness = _texture;
			break;
		case NuttyMaterialStage::OCCLUSION:
			_material->occlusion = _texture;
			break;
		}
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
