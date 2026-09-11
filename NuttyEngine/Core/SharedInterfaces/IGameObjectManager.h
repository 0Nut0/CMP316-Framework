#pragma once
#include <string>
#include "External/entt/entt.hpp"
#include "Components/TransformComponent.h"
namespace Nutty 
{
	class NuttyGameObject;

	//struct INuttyGameObjectManager 
	//{
	//protected:

	//	virtual std::map<entt::entity, NuttyGameObject*>* GetGameObjects() = 0;

	//public:
	//	template<typename GameObjectType>
	//	inline NuttyGameObject* CreateObject(std::string _name, bool _isRenderable)
	//	{
	//		//create a entity in the ecs and place the GameObject into the Map, return a pointer to the GameObject1
	//		NuttyEntity* entity = ecs->Create(_name, _isRenderable);

	//		if (entity)
	//		{
	//			Nutty::NuttyTransformComponent* transform = ecs->AddComponent<Nutty::NuttyTransformComponent>(entity->ent);

	//			transform->position = { 0,0,0 };
	//			transform->centreOrigin = true;
	//			transform->scale = { 1,1,1 };

	//			GetGameObjects()->at(entity->ent) = new GameObjectType(ecs, entity);
	//			return GetGameObjects(entity->ent);
	//		}
	//		assert("Cannot create game object");
	//		return nullptr;
	//	}

	//	virtual NuttyGameObject* GetGameObject(entt::entity _entity) = 0;
	//	virtual ~INuttyGameObjectManager() = default;
	//};
}