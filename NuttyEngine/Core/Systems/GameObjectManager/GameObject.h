#pragma once 
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"

#ifdef COMPILING
	#define GAMEOBJECT_API __declspec(dllexport)
#else
	#define GAMEOBJECT_API __declspec(dllimport)
#endif


namespace Nutty 
{
	class INuttyECS;
	class GAMEOBJECT_API NuttyGameObject
	{
	public:
		NuttyGameObject() = default;
		NuttyGameObject(Nutty::INuttyECS* _ecs, const std::string& _name);
		virtual ~NuttyGameObject() = default;
		virtual void Init();
		virtual void OnUpdate(float _dt);
		virtual void OnCollisionEnter(entt::entity _other);

		NuttyEntity GetEntity();

	protected:
		NuttyEntity entity;
		INuttyECS* ecs;
	};
}