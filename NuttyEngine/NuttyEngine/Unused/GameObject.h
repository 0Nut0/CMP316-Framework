
#pragma once
#include "Component.h"
#include <map>
#include <typeinfo>
#include <vector>
#include <memory>
namespace Nutty 
{



	class GameObject 
	{
	public:
		
		
		GameObject(std::string name = "");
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
			//add the component to the map and return its identifier(name), map is useful as lookups are really fast
			std::type_info info;
			info = typeid(CompType);
			char* name = info.name();
			//components[] = std::make_unique<CompType>();
			return name;

		}

	private:
		//store components in a map
		//maps from component name/typename to a pointer to that component, each GO has ownership of its components
		std::map<char*, std::unique_ptr<Component>> components;
		bool alive = true;

		
		
	};
}
