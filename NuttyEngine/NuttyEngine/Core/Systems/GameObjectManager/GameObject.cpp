#include "GameObject.h" 
#include "Systems/ECS/NuttyECS.h"
namespace Nutty 
{
	NuttyGameObject::NuttyGameObject(NuttyECS* _ecs, NuttyEntity* _entity)
	{
		entity = *_entity;
		ecs = _ecs;
	}

	NuttyGameObject::~NuttyGameObject()
	{
	
	}

	void NuttyGameObject::OnCollisionEnter(entt::entity _other)
	{
		//called via physics on a collision
	}
}