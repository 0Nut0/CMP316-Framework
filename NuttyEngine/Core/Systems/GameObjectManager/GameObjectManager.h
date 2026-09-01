//#pragma once 
//#include <string>
//#include <map>
//#include "External/entt/entt.hpp"
//#include "SharedInterfaces/IGameObjectManager.h"
//namespace Nutty 
//{
//	class NuttyGameObject;
//	class NuttyECS;
//	class NuttyGameObjectManager : public INuttyGameObjectManager
//	{
//	public:
//		NuttyGameObjectManager();
//		~NuttyGameObjectManager();
//
//		void Init(NuttyECS* _ecs);
//		void Shutdown();
//
//		
//		NuttyGameObject* GetGameObject(entt::entity _entity) override;
//		
//		std::map<entt::entity, NuttyGameObject*>* GetGameObjects() override;
//
//
//	private:
//		std::map<entt::entity, NuttyGameObject*> gameObjects;
//		NuttyECS* ecs;
//	};
//}