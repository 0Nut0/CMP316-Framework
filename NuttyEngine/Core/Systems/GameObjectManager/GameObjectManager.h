#pragma once 
#include <string>
#include <map>
#include "External/entt/entt.hpp"
#include "GameObject.h"

#define GAMEOBJECTMANAGER_H

namespace Nutty 
{
	struct NuttySystem;
	class NuttyECS;
	class NuttyGameObjectManager
	{
	public:
		NuttyGameObjectManager();
		~NuttyGameObjectManager();

		void Init(NuttySystem* _system);
		void Shutdown();
		void Update(float _dt);

		template<typename ObjectType> 
		requires std::derived_from<ObjectType,NuttyGameObject>
		inline ObjectType* CreateGameObject(const std::string& _name) //calling this creates and places the gameobject into a container
		{
			NuttyGameObject* obj = new ObjectType(system, _name);

			gameObjects[obj->GetEntity().ent] = std::unique_ptr<NuttyGameObject>(obj);

			obj->Init();

			return (ObjectType*)obj;
		}

		template <typename ObjectType>
		requires std::derived_from<ObjectType, NuttyGameObject>
		inline ObjectType* GetGameObject(entt::entity _entity) 
		{
			return (ObjectType*)gameObjects[_entity].get();
		}

		
		std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* GetGameObjects();


	private:
		std::map<entt::entity, std::unique_ptr<NuttyGameObject>> gameObjects; // mapping entities to an iterator for the gameobject vector

		//std::vector<std::unique_ptr<NuttyGameObject>> gameObjects;

		NuttyECS* ecs;
		Nutty::NuttySystem* system;
	};
}