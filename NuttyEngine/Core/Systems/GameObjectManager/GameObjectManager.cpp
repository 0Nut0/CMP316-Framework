//#include "GameObjectManager.h"
//#include "GameObject.h"
//#include "Systems/ECS/NuttyECS.h"
//#include "Components/TransformComponent.h"
//namespace Nutty 
//{
//	NuttyGameObjectManager::NuttyGameObjectManager() : INuttyGameObjectManager()
//	{
//
//	}
//
//	NuttyGameObjectManager::~NuttyGameObjectManager()
//	{
//	}
//
//	void NuttyGameObjectManager::Init(NuttyECS* _ecs)
//	{
//		ecs = _ecs;
//	}
//
//	void NuttyGameObjectManager::Shutdown()
//	{
//		for (auto& it : gameObjects) 
//		{
//			delete it.second;
//		}
//		gameObjects.clear();
//	}
//
//
//
//	NuttyGameObject* NuttyGameObjectManager::GetGameObject(entt::entity _entity)
//	{
//		if (gameObjects.contains(_entity)) 
//		{
//			return gameObjects[_entity];
//		}
//		return nullptr;
//	}
//
//	std::map<entt::entity, NuttyGameObject*>* NuttyGameObjectManager::GetGameObjects()
//	{
//		return &gameObjects;
//	}
//
//}