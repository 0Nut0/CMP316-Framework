#include "GameObjectManager.h"
#include <iostream>
Nutty::GameObjectManager::GameObjectManager(size_t instances)
{
	//create object pool and setup player object
	pool = new ObjectPool<GameObject>(instances);
	Player = nullptr;
}

Nutty::GameObjectManager::~GameObjectManager()
{

	
}

void Nutty::GameObjectManager::Update(float dt)
{
	//call update on all GameObjects
	for (auto it : allObjects) 
	{
		GameObject* obj = it.second;
		if (!obj->isAlive()) 
		{
			//call destructor of object
			obj->~GameObject();
		}

		obj->Update(dt);
	}
}

Nutty::GameObject* Nutty::GameObjectManager::Create(std::string _name)
{
	//create object in the pool, add it to the collection and return a pointer to it
	std::cout << "Creating : " << _name <<std::endl;
	GameObject* ptr = pool->Create(_name);
	allObjects[_name] = ptr;

	return ptr;
}

Nutty::GameObject* Nutty::GameObjectManager::Get(std::string _name)
{
	return allObjects[_name];
}

void Nutty::GameObjectManager::CreatePlayer(std::string _name)
{
	std::cout << "Creating : " << "Player" << std::endl;
	//utility function for creating the player. player stored out of the pool for simplicity
	Player = new GameObject(_name);
}
