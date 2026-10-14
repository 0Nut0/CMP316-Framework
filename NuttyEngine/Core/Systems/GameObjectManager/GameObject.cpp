#include "GameObject.h"
#include "GameObject.h" 
#include "SharedInterfaces/NuttyIECS.h"
#include <iostream>

namespace Nutty 
{
	NuttyGameObject::NuttyGameObject(Nutty::NuttySystem* _system, const std::string& _name)
	{
		system = _system;

		entity = *system->nutty_ECS->Create(_name,true);
		NuttyEntity* worldTransformEnt = system->nutty_ECS->Create((_name)+"world transform", false);

		worldTransformEntity = *worldTransformEnt;

		

		//similar to ue5, we have a transform that is the root of the object

		system->nutty_Transformer->MakeEntityParentOf(worldTransformEnt, &entity);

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

	NuttyEntity NuttyGameObject::GetWorldTransformEntity() const
	{
		return worldTransformEntity;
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