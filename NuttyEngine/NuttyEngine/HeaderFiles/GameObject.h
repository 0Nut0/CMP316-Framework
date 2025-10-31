
#pragma once
#include "Component.h"
#include <map>
#include <typeinfo>
namespace Nutty 
{
	//describes the layout of components in a structure 

	class GameObject 
	{
	public:
		
		GameObject();
		~GameObject();
		
		void HandleInput(float dt);
		void Update(float dt);
		
		bool isAlive();

		template<typename CompType>
		CompType* GetComponent()
		{
			//get the derived type of the parent and return a pointer to that component
			std::type_info info;
			info = typeid(CompType);
			return components[info.name()];
		}

		template<class CompType>
		char* AddComponent() 
		{
			//factory creates component and returns a pointer to it.
			//generate a typeID and add the pointer to the map, return the typeID

			//USE THIS:
			//std::type_info info;
			//info = typeid(_type);
			//components[info.name()] = 
			//return info.name()

		}

	private:
		//Object will only ever have a single type of component mapped by the components typeID
		std::map<char*,Component*> components;
		bool alive = true;

		
		
	};
}
