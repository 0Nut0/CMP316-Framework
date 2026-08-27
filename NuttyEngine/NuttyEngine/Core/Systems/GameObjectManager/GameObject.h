#pragma once 
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
namespace Nutty 
{
	class NuttyECS;
	class NuttyGameObject
	{
	public:
		NuttyGameObject(NuttyECS* _ecs , NuttyEntity* _entity);
		virtual ~NuttyGameObject();
		virtual void OnCollisionEnter(entt::entity _other);

	protected:
		NuttyEntity entity;
		NuttyECS* ecs;
	};
}