#pragma once
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
namespace Nutty 
{
	//struct NuttyEntity;
	//ECS interface class used to get around dll boundary problems with the entt::registry
	class INuttyECS 
	{
	protected:
		////called internally by engine
		//virtual void ECSAddComponent(NuttyEntity entity ,entt::type_info _info) = 0;
		//virtual void* ECSGetComponent(NuttyEntity entity,entt::type_info _info) = 0;
		//virtual void* ECSGetComponent(entt::entity entity,entt::type_info _info) = 0;
		//virtual void ECSAddComponent(entt::entity _entity, entt::type_info _info) = 0;

	public:

		//called by the game / editor 
		virtual entt::registry* Registry() = 0;
		virtual NuttyEntity* Create(const std::string& name, bool isRenderable) = 0;
		virtual NuttyEntity GetEntityByName(const std::string& _name) = 0;
		virtual bool IsValidEntity(NuttyEntity* _ent) = 0;
		virtual void Clear() = 0;
		virtual entt::meta_ctx* GetMetaContext() = 0;

		//inline functions are copied into the dll translation unit during compile time, this will allow templates which virtual functions dont allow in c++
		//template<typename ComponentType>
		//inline ComponentType* AddComponent(NuttyEntity _entity)
		//{
		//	//get the meta type based on the template type and pass it onto the concrete ECS instance
		//	//entt::type_info info = entt::meta_factory<ComponentType>();
		//	//auto type = entt::resolve<ComponentType>();
		//	entt::type_info info = entt::type_id<ComponentType>();
		//	ECSAddComponent(_entity, info);
		//	return (ComponentType*)ECSGetComponent(_entity,info);
		//	
		//}
		//template<typename ComponentType>
		//inline ComponentType* AddComponent(entt::entity _entity)
		//{
		//	//get the meta type based on the template type and pass it onto the concrete ECS instance
		//	//entt::type_info info = entt::meta_factory<ComponentType>();
		//	//auto type = entt::resolve<ComponentType>();
		//	entt::type_info info = entt::type_id<ComponentType>();
		//	ECSAddComponent(_entity, info);
		//	return (ComponentType*)ECSGetComponent(_entity,info);
		//}

		//template<typename ComponentType>
		//inline ComponentType* GetComponent(NuttyEntity _entity)
		//{
		//	entt::type_info info = entt::type_id<ComponentType>();
		//	return (ComponentType*)ECSGetComponent(_entity.ent,info);
		//}
		//template<typename ComponentType>
		//inline ComponentType* GetComponent(entt::entity _entity)
		//{
		//	entt::type_info info = entt::type_id<ComponentType>();
		//	return (ComponentType*)ECSGetComponent(_entity,info);
		//}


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