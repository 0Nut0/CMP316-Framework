#include "GameObject.h"
#include <iostream>
namespace Nutty 
{
	GameObject::GameObject(std::string _name)
	{
		std::cout << "GameObject : " << _name <<" Created" << std::endl;
	}
	
	GameObject::~GameObject()
	{
		std::cout << "GameObjectDestroyed" << std::endl;



	}
	void GameObject::HandleInput(float dt)
	{

	}
	void GameObject::Update(float dt)
	{
		//iterate over the map and update objects
		for (const auto& it : components) 
		{
			it.second->Update(dt);
		}
	}
	bool GameObject::isAlive()
	{
		return alive;
	}
}