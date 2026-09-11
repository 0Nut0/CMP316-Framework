#include "NuttyECS.h"
#include "NuttyEntity.h"
#include "Components/CameraComponent.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/ResourceInfoComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/NuttyPlayerComponent.h"
#include "Systems/GameObjectManager/GameObject.h"
using namespace entt::literals;

namespace Nutty
{
	NuttyECS::NuttyECS()
	{

	}
	
	void NuttyECS::Init()
	{
		//register Types for each engine component with the entt::meta reflection system
	
		meta = new entt::meta_ctx();
		entt::meta_ctx& current = entt::locator<entt::meta_ctx>::value_or();
		std::swap<entt::meta_ctx>(current,*meta);
		selectedRegistry = REGISTRY::MAIN;
		currentRegistry = &registry;
	}

	void NuttyECS::Shutdown() 
	{
		
	}

	void NuttyECS::Clear()
	{
		registry.clear();
		//registry.compact();
		trackingMap.clear();
		gameObjects.clear();

		entt::meta_reset(*meta);
	
	}

	entt::registry* NuttyECS::Registry()
	{
		switch (selectedRegistry) 
		{
		case REGISTRY::DEBUG:
				return &debugRegistry;
		case REGISTRY::MAIN:
			return &registry;
		
		default:
			return &registry;
		}
	}

	entt::meta_ctx* NuttyECS::GetMetaContext() 
	{
		return meta;
	}

	//CALL THIS BEFORE CREATING ANY ENTITIES 
	void NuttyECS::SetCurrentRegistry(REGISTRY _selectedRegistry) 
	{
		switch (_selectedRegistry) 
		{
		case REGISTRY::DEBUG:
			currentRegistry = &debugRegistry;
			break;
		case REGISTRY::MAIN:
			currentRegistry = &registry;
			break;
		default:
			currentRegistry = &registry;
		}
	}


	NuttyEntity* NuttyECS::Create(const std::string& _name, bool isRenderable)
	{
		//create the entity and add to the current registry
		
		if (!currentRegistry)
			return new NuttyEntity();

		entt::entity e = currentRegistry->create();

		NuttyEntity* entity = AddComponent<NuttyEntity>(e);

		entity->ent = e;
		entity->_name = _name;

		//if the object is a renderable object then attach resource and render info components with default parameters
		if (isRenderable) 
		{
			NuttyResourceInfoComponent* resourceInfo = AddComponent<NuttyResourceInfoComponent>(e);
			NuttyRenderInfoComponent* renderInfo = AddComponent<NuttyRenderInfoComponent>(e);
			NuttyTransformComponent* transform = AddComponent<NuttyTransformComponent>(e);

			//nfoComponent* _resourceInfo = GetComponent<NuttyResourceInfoComponent>(e);
			//NuttyRenderInfoComponent* _renderInfo = GetComponent<NuttyRenderInfoComponent>(e);

			transform->position = { 0,0,0 };
			transform->rotationAngles = { 0,0,0 };
			transform->centreOrigin = false;
			transform->scale = { 1,1,1 };
			transform->isValid = true;

			resourceInfo->resourceID = _name;
			renderInfo->visible = true;
			renderInfo->shader = "DefaultShader";
			renderInfo->topology = NuttyTopology::TRI_LIST;
		}
		entity->isValid = true;
		//add to tracking map 
		trackingMap[_name] = *entity;

		return entity;
	}

	void NuttyECS::Update(float _dt) 
	{
		for (auto& it : gameObjects) 
		{
			if(it.second)
				it.second->OnUpdate(_dt);
		}
	}

	bool NuttyECS::IsValidEntity(NuttyEntity* _entity) 
	{
		return registry.valid(_entity->ent);
	}

	NuttyEntity NuttyECS::GetEntityByName(const std::string& _name) 
	{
		//simply return the entity from the tracking map
		return trackingMap[_name];
	}
	std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* NuttyECS::GetGameObjects() 
	{
		return &gameObjects;
	}
}