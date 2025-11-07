
#include "entt/entt.hpp"
#include "Component.h"
namespace Nutty 
{
	//brief:
	/*
		Cannot make interface for this class as there would be less of a logical way
		to interface with this class as it is illegal to have templated virtual functions in c++
		so instead provide the ecs itself as a pointer to the game, and the linker behaves since the functions are marked as inline.
		

		
	*/

	struct NuttyEntity 
	{
		//wraps an entt entity for extra information
		std::string _name;
		entt::entity ent;
	};
	//Entity Component System Abstraction using Entt
	class NuttyECS 
	{
	public:
		inline NuttyECS() 
		{
		
		};
		inline ~NuttyECS() 
		{
		
		};

		//called through the interface, these wrap the existing template function as virtual templates are not allowed in C++

		//clears the Entity tracking map
		inline void clear() 
		{
			currentRegistry->clear();
		};
		inline void SetRegistry(entt::registry* _reg) 
		{
			currentRegistry = _reg;
		}
		
		inline NuttyEntity Get(std::string _name)
		{
			return trackingMap[_name];
		};
		inline NuttyEntity create(std::string _name) 
		{
			//create the entity and add to the current registry
			NuttyEntity entity;
			entity._name = _name;
			entity.ent = currentRegistry->create();

			//add to tracking map 
			trackingMap[_name] = entity;


			return entity;

		}
		inline bool destroy(Nutty::NuttyEntity _entity) 
		{
			entt::entity ent = _entity.ent;

			//check if the entity actually exists
			if (currentRegistry->valid(ent))
			{
				currentRegistry->destroy(ent);
				return true;
			}
			return false;
		}
	
		template<typename ComponentType>
		bool AddComponent(NuttyEntity _entity) 
		{
			if (currentRegistry->valid(_entity.ent)) 
			{
				currentRegistry->emplace<ComponentType>(_entity.ent);
				return true;
			}
			return false;
		}

		template<typename ComponentType>
		ComponentType* GetComponent(NuttyEntity _entity) 
		{
			//again check if it exists and use try get to return a pointer to the component, if the component doesnt exist it will be a nullptr
			entt::entity ent = _entity.ent;
			if (currentRegistry->valid(ent)) 
			{
				return currentRegistry->try_get<ComponentType>(ent);
			}
		}

	private:
		entt::registry* currentRegistry;
		std::map<std::string, NuttyEntity> trackingMap;
	};
}