//
//#include "External/entt/entt.hpp"
//#include <iostream>
//#include <memory>
//#include "Components/ResourceInfoComponent.h"
//#include "Components/RenderInfoComponent.h"
//#include "Systems/ECS/NuttyEntity.h"
//namespace Nutty 
//{
//	//brief:
//	/*
//	
//		inline makes it so the entire function definition is copied into the DLL files Translation unit at compile time
//		so the dll ends up with its own version of said function.
//
//		for the functionality im going for this is fine as the game is the only thing that will actually use the ECS
//		entities will still be efected the same way they should normally be. Its doen this way purely to avoid making 
//		wrapper functions for adding or getting components (i can keep a less reppettitive approach with less interacting with actual engine code to interacting with this system).
//		
//
//		
//	*/
//
//
//	//Entity Component System Abstraction using Entt
//	class NuttyECS 
//	{
//	public:
//		inline NuttyECS() 
//		{
//
//		};
//		inline ~NuttyECS() 
//		{
//		};
//
//		//called through the interface, these wrap the existing template function as virtual templates are not allowed in C++
//
//
//		inline entt::registry* Registry() 
//		{
//			return &currentRegistry;
//		}
//
//		//clears the Entity tracking map
//		inline void clear() 
//		{
//			currentRegistry.clear();
//		};
//		
//
//		
//		inline NuttyEntity Get(std::string _name)
//		{
//			return trackingMap[_name];
//		};
//		inline NuttyEntity create(std::string _name) 
//		{
//			//create the entity and add to the current registry
//
//			entt::entity e = currentRegistry.create();
//
//			Nutty::NuttyEntity* entity = AddComponent<Nutty::NuttyEntity>(e);
//			entity->ent = e;
//			entity->_name = _name;
//
//			NuttyResourceInfoComponent* resourceComp = AddComponent<Nutty::NuttyResourceInfoComponent>(e);
//			NuttyRenderInfoComponent* renderComp = AddComponent<Nutty::NuttyRenderInfoComponent>(e);
//
//
//			//add to tracking map 
//			trackingMap[_name] = *entity;
//
//
//			return *entity;
//
//		}
//		inline bool destroy(Nutty::NuttyEntity _entity) 
//		{
//			entt::entity ent = _entity.ent;
//
//			//check if the entity actually exists
//			if (currentRegistry.valid(ent))
//			{
//				currentRegistry.destroy(ent);
//				return true;
//			}
//			return false;
//		}
//	
//		template<typename ComponentType>
//		ComponentType* AddComponent(NuttyEntity _entity) 
//		{
//			const std::type_info* componentToAdd = &typeid(ComponentType);
//			if (currentRegistry.valid(_entity.ent))
//			{
//				//if this component isnt already on this entity
//				if (!currentRegistry.try_get<ComponentType>(_entity.ent))
//				{
//						currentRegistry.emplace<ComponentType>(_entity.ent);
//						std::cout << "Added : " << componentToAdd->name() << " to Entity : " << _entity._name << std::endl;
//						return &currentRegistry.get<ComponentType>(_entity.ent);
//				}
//				else
//				{
//					std::cout << "COMPONENT : " << componentToAdd->name() << " ALREADY EXISTS ON ENTITY : " << _entity._name << std::endl;
//				}
//			}
//			else 
//			{
//				std::cout << "ENTITY DOES NOT EXIST IN REGISTRY PLEASE USE THE CREATE() METHOD TO CREATE ENTITY IN THE REGISTRY" << std::endl;
//			}
//			return nullptr;
//		}
//
//		template<typename ComponentType>
//		ComponentType* AddComponent(entt::entity _entity)
//		{
//			const std::type_info* componentToAdd = &typeid(ComponentType);
//			if (currentRegistry.valid(_entity))
//			{
//				//if this component isnt already on this entity
//				if (!currentRegistry.try_get<ComponentType>(_entity))
//				{
//					currentRegistry.emplace<ComponentType>(_entity);
//					return &currentRegistry.get<ComponentType>(_entity);
//				}
//			}
//			return nullptr;
//		}
//
//
//
//		template<typename ComponentType>
//		ComponentType* GetComponent(NuttyEntity _entity) 
//		{
//			//again check if it exists and use try get to return a pointer to the component, if the component doesnt exist it will be a nullptr
//			entt::entity ent = _entity.ent;
//			if (currentRegistry.valid(ent))
//			{
//				return currentRegistry.try_get<ComponentType>(ent);
//			}
//		}
//
//		template<typename ComponentType>
//		ComponentType* GetComponent(entt::entity _entity)
//		{
//			//again check if it exists and use try get to return a pointer to the component, if the component doesnt exist it will be a nullptr
//			if (currentRegistry.valid(_entity))
//			{
//				return currentRegistry.try_get<ComponentType>(_entity);
//			}
//		}
//
//
//		
//
//
//
//
//	private:
//		entt::registry currentRegistry;
//		std::map<std::string, NuttyEntity> trackingMap;
//	};
//}