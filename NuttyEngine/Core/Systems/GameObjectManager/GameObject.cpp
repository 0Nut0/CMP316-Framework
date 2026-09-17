#include "GameObject.h" 
#include "SharedInterfaces/NuttyIECS.h"
#include <iostream>

namespace Nutty 
{
	NuttyGameObject::NuttyGameObject(Nutty::NuttySystem* _system, const std::string& _name)
	{
		system = _system;

		std::cout << "I Am GameObject : " << _name << ", Creating Entity" << std::endl;
		entity = *system->nutty_ECS->Create(_name,true);

	}


	void NuttyGameObject::Init() 
	{
		//called after creation
		

	}

	void NuttyGameObject::OnCollisionEnter(entt::entity _other)
	{
		//called via physics on a collision
	}

	NuttyEntity NuttyGameObject::GetEntity() const
	{
		return entity;
	}

	void NuttyGameObject::OnUpdate(float _dt) 
	{
		//called each frame
	}

	//NuttyEntity NuttyGameObject::GetEntity() const
	//{
	//	return entity;
	//}
}