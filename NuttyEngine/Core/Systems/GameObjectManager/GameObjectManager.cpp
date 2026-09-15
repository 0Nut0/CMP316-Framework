#include "GameObjectManager.h"
//#include "GameObject.h"
#include "Systems/ECS/NuttyECS.h"
#include "Components/TransformComponent.h"
namespace Nutty 
{
	NuttyGameObjectManager::NuttyGameObjectManager()
	{

	}

	NuttyGameObjectManager::~NuttyGameObjectManager()
	{
		gameObjects.clear();
	}

	void NuttyGameObjectManager::Init(NuttySystem* _system)
	{
		system = _system;
	}

	std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* NuttyGameObjectManager::GetGameObjects()
	{
		return &gameObjects;
	}

	void NuttyGameObjectManager::Update(float _dt) 
	{
		//update all game objects
		for (auto& it : gameObjects) 
		{
			it.second->OnUpdate(_dt);
		}
	}


}