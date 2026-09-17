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
	}

	void NuttyGameObjectManager::Init(NuttySystem* _system)
	{
		system = _system;
	}

	void NuttyGameObjectManager::Shutdown() 
	{
		for (auto* it : gameObjects) 
		{
			delete it;

		}
		gameObjects.clear();
	}

	void NuttyGameObjectManager::Update(float _dt) 
	{
		//update all game objects
		for (auto& it : gameObjects) 
		{
			it->OnUpdate(_dt);
		}
	}


}