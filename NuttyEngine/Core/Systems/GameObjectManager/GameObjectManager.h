#pragma once 
#include <string>
#include <map>
#include "External/entt/entt.hpp"
#include "GameObject.h"
#include "Helpers/NuttySearchHelpers.h"

#include <algorithm>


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

		//create a game object. Must inherit from NuttyGameObject
		template<typename ObjectType> 
		requires std::derived_from<ObjectType,NuttyGameObject>
		inline ObjectType* CreateGameObject(const std::string& _name) //calling this creates and places the gameobject into a container
		{
			NuttyGameObject* obj = new ObjectType(system, _name);
			obj->Init();

			gameObjects.push_back(obj);

			//sort the vector based on entity each time a new object is added
			std::sort(gameObjects.begin(), gameObjects.end(), [](const Nutty::NuttyGameObject* _A, const Nutty::NuttyGameObject* _b)
				{
					return _A->GetEntity().ent < _b->GetEntity().ent;
				});
			

			return (ObjectType*)obj;
		}

		template <typename ObjectType>
		requires std::derived_from<ObjectType, NuttyGameObject>
		inline ObjectType* GetGameObject(entt::entity _entity) 
		{
			return (ObjectType*)NuttySearchHelper::GameObjectBinarySearch(gameObjects, _entity);
		}

	private:
		std::vector<NuttyGameObject*> gameObjects;

		NuttyECS* ecs;
		Nutty::NuttySystem* system;
	};
}