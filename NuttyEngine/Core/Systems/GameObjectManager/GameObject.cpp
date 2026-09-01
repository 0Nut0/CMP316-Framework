#include "GameObject.h" 
#include "SharedInterfaces/NuttyIECS.h"
#include <iostream>

namespace Nutty 
{
	NuttyGameObject::NuttyGameObject(INuttyECS* _ecs, const std::string& _name)
	{
		ecs = _ecs;

		std::cout << "I Am GameObject : " << _name << ", Creating Entity" << std::endl;
		entity = *ecs->Create(_name,true);

	}


	void NuttyGameObject::Init() 
	{
		//called after creation
	}

	void NuttyGameObject::OnCollisionEnter(entt::entity _other)
	{
		//called via physics on a collision
	}

	void NuttyGameObject::OnUpdate(float _dt) 
	{
		//called each frame
	}

	NuttyEntity NuttyGameObject::GetEntity()
	{
		return entity;
	}
}