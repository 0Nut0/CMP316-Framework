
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

		//clears the Entity tracking map
		void clear();
		void SetRegistry(entt::registry* _reg);
		
		
	private:
		entt::registry* currentRegistry;
		std::map<std::string, NuttyEntity> trackingMap;
	};
}