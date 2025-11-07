
#include "entt/entt.hpp"
#include "Component.h"
namespace Nutty 
{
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
		NuttyECS();
		~NuttyECS();

		//called through the interface, these wrap the existing template function as virtual templates are not allowed in C++

		//clears the Entity tracking map
		void clear();
		void SetRegistry(entt::registry* _reg);
		
		NuttyEntity Get(std::string _name);
		NuttyEntity create(std::string _name);
		bool destroy(Nutty::NuttyEntity);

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
		Component* GetComponent(NuttyEntity _entity) 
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