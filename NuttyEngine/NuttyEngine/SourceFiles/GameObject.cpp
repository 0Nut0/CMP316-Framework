#include "GameObject.h"
#include <iostream>
namespace Nutty 
{
	GameObject::GameObject() 
	{
		std::cout << "GameObject Created" << std::endl;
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
		//updates all components
		for(auto it : components)
		{
			it.second->Update(dt);
		}
	}
	bool GameObject::isAlive()
	{
		return alive;
	}
}