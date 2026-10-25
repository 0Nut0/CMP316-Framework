#pragma once
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
namespace Nutty 
{
	enum class REGISTRY
	{
		DEBUG,
		MAIN
	};


	class INuttyECS 
	{

	public:

		//called by the game / editor 
		virtual entt::registry* Registry() = 0;
		//virtual std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* GetGameObjects() = 0;
		virtual void Clear() = 0;

		virtual NuttyEntity Create(const std::string& name, bool isRenderable) = 0;
		virtual NuttyEntity GetEntityByName(const std::string& _name) = 0;
		virtual bool IsValidEntity(NuttyEntity* _ent) = 0;
		
		virtual void SetCurrentRegistry(REGISTRY _selectedRegistry) = 0;
		virtual entt::meta_ctx* GetMetaContext() = 0;

		//used to call update for all gameObjects
		virtual void Update(float _dt) = 0;

		virtual ~INuttyECS() = default;

		//these need to be in interface as virtual templates are illegal in c++
		template<typename ComponentType>
		inline ComponentType* AddComponent(const NuttyEntity& _entity)
		{
			if (Registry()->all_of<ComponentType>(_entity.ent)) 
			{
				return &Registry()->get<ComponentType>(_entity.ent);
			}
			return &Registry()->emplace<ComponentType>(_entity.ent);
		}
		template<typename ComponentType>
		inline ComponentType* AddComponent(entt::entity _entity)
		{
			return &Registry()->emplace<ComponentType>(_entity);

		}
		template<typename ComponentType>
		inline ComponentType* GetComponent(const NuttyEntity& _entity)
		{
			return Registry()->try_get<ComponentType>(_entity.ent);
		}
		template<typename ComponentType>
		inline ComponentType* GetComponent(entt::entity _entity)
		{
			return Registry()->try_get<ComponentType>(_entity);

		}

	};
}





