#include "GameObjectManager.h"
#include "GameObject.h"
#include "Systems/ECS/NuttyECS.h"
namespace Nutty 
{
	NuttyGameObjectManager::NuttyGameObjectManager() : INuttyGameObjectManager()
	{

	}

	NuttyGameObjectManager::~NuttyGameObjectManager()
	{
	}

	void NuttyGameObjectManager::Init(NuttyECS* _ecs)
	{
		ecs = _ecs;
	}

	void NuttyGameObjectManager::Shutdown()
	{
	
	}

	NuttyGameObject* NuttyGameObjectManager::CreateObject(std::string _name, bool _isRenderable)
	{
		//create a entity in the ecs and place the GameObject into the Map, return a pointer to the GameObject
		
		NuttyEntity* entity = ecs->Create(_name,_isRenderable);

		if (entity) 
		{
			gameObjects[entity->ent] = new NuttyGameObject(ecs,entity);
			return gameObjects[entity->ent];
		}
		
		assert("Cannot create game object");
		return nullptr;
	}

	NuttyGameObject* NuttyGameObjectManager::GetGameObject(entt::entity _entity)
	{
		if (gameObjects.contains(_entity)) 
		{
			return gameObjects[_entity];
		}
		return nullptr;
	}

}