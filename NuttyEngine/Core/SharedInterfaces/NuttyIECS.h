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

	class NuttyGameObject;

	class INuttyECS 
	{

	protected:
		virtual NuttyGameObject* RegisterGameObject(NuttyGameObject* _gameObject) = 0;
	public:

		//called by the game / editor 
		virtual entt::registry* Registry() = 0;
		virtual std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* GetGameObjects() = 0;
		virtual void Clear() = 0;

		virtual NuttyEntity* Create(const std::string& name, bool isRenderable) = 0;
		virtual NuttyEntity GetEntityByName(const std::string& _name) = 0;
		virtual bool IsValidEntity(NuttyEntity* _ent) = 0;
		
		virtual void SetCurrentRegistry(REGISTRY _selectedRegistry) = 0;
		virtual entt::meta_ctx* GetMetaContext() = 0;

		//used to call update for all gameObjects
		virtual void Update(float _dt) = 0;

		virtual ~INuttyECS() = default;

		//these need to be in interface as virtual templates are illegal in c++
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
		template <typename ObjectType>
		requires std::derived_from<ObjectType, NuttyGameObject>//makes sure the type we are instantiating is a derived class of NuttyGameObject
		ObjectType* CreateGameObject(const std::string& _name)
		{
			NuttyGameObject* obj = RegisterGameObject(new ObjectType(this,_name));
			if (obj) 
			{
				return (ObjectType*)(obj);
			}
			return nullptr;
		}

		template <typename ObjectType>
		requires std::derived_from<ObjectType, NuttyGameObject>
		ObjectType* GetGameObject(entt::entity _entity) 
		{
			return (ObjectType*)(GetGameObjects()->at(_entity).get());
		}
	};
}





