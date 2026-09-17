#pragma once 
#include <string>
#include <map>
#include "External/entt/entt.hpp"
#include "GameObject.h"
#include "Helpers/NuttySearchHelpers.h"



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

			NuttyGameObject* obj = new ObjectType(_name, system);
			obj->Init();

			gameObjects.push_back(obj);

			//sort the vector based on entity each time a new object is added

			std::sort(gameObjects.begin(), gameObjects.end(), [](NuttyGameObject* A, NuttyGameObject* B)
				{
					if (A->GetEntity().ent > B->GetEntity().ent)
					{
						return A;
					}
					else
					{
						return B;
					}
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