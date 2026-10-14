#pragma once 
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/ResourceInfoComponent.h"
#include "Engine/NuttySystem.h" 
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"

#ifdef COMPILING
	#define GAMEOBJECT_API __declspec(dllexport)
#else
	#define GAMEOBJECT_API __declspec(dllimport)
#endif



namespace Nutty 
{
	class NuttyPlayerSystem;
	class GAMEOBJECT_API NuttyGameObject
	{
	public:
		NuttyGameObject() = default;
		NuttyGameObject(Nutty::NuttySystem* _system ,const std::string& _name);
		virtual ~NuttyGameObject() = default;
		virtual void Init();
		virtual void OnUpdate(float _dt);
		virtual void OnCollisionEnter(entt::entity _other);

		NuttyEntity GetEntity() const;
		NuttyEntity GetWorldTransformEntity() const;



	protected:
		bool active;
		NuttyEntity entity;
		NuttyEntity worldTransformEntity;
		NuttySystem* system;
	};
}