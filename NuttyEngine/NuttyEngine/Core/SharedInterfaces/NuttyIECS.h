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
	//struct NuttyEntity;
	//ECS interface class used to get around dll boundary problems with the entt::registry
	class INuttyECS 
	{

	public:

		//called by the game / editor 
		virtual entt::registry* Registry() = 0;
		virtual NuttyEntity* Create(const std::string& name, bool isRenderable) = 0;
		virtual NuttyEntity GetEntityByName(const std::string& _name) = 0;
		virtual bool IsValidEntity(NuttyEntity* _ent) = 0;
		virtual void Clear() = 0;
		virtual void SetCurrentRegistry(REGISTRY _selectedRegistry) = 0;
		virtual entt::meta_ctx* GetMetaContext() = 0;

		template<typename ComponentType>
		inline ComponentType* AddComponent(NuttyEntity _entity)
		{
			return &Registry()->emplace<ComponentType>(_entity.ent);
		}
		template<typename ComponentType>
		inline ComponentType* AddComponent(entt::entity _entity)
		{
			return &Registry()->emplace<ComponentType>(_entity);

		}
		template<typename ComponentType>
		inline ComponentType* GetComponent(NuttyEntity _entity)
		{
			return Registry()->try_get<ComponentType>(_entity.ent);
		}
		template<typename ComponentType>
		inline ComponentType* GetComponent(entt::entity _entity)
		{
			return Registry()->try_get<ComponentType>(_entity);

		}




		virtual ~INuttyECS() = default;
	};
}