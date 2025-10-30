#include "GameObjectManager.h"

Nutty::GameObjectManager::GameObjectManager(size_t instances)
{
	//create object pool and setup player object
	pool = new ObjectPool<GameObject>(instances);
}

Nutty::GameObjectManager::~GameObjectManager()
{

	
}

void Nutty::GameObjectManager::Update(float dt)
{
	//call update on all GameObject pointersin the vector
	for (auto it : allObjects) 
	{
		it->Update(dt);
	}
}

void Nutty::GameObjectManager::Create()
{
	GameObject* ptr = pool->Create();
	allObjects.push_back(ptr);

}

void Nutty::GameObjectManager::CreatePlayer()
{
	Player = pool->Create();
}
