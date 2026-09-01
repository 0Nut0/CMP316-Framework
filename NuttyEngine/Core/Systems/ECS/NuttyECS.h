
#pragma once
#include "SharedInterfaces/NuttyIECS.h"
namespace Nutty 
{
	class NuttyGameObject;
	class NuttyECS : public INuttyECS 
	{
	public:
		NuttyECS();

		void Init();
		void Shutdown();
		void Clear() override;

		entt::registry* Registry();
		entt::meta_ctx* GetMetaContext() override;


		//used by Game or Other Application
		NuttyEntity* Create(const std::string& _name, bool isRenderable) override;
		//NuttyEntity* CreateDebugEntity(const std::string& _name);

		virtual NuttyGameObject* RegisterGameObject(NuttyGameObject* _object) override;

		//NuttyGameObject* GetGameObject(entt::entity _entity);
		std::map<entt::entity, std::unique_ptr<NuttyGameObject>>* GetGameObjects() override;



		NuttyEntity GetEntityByName(const std::string& name) override;
		bool IsValidEntity(NuttyEntity* _ent) override;
		
		void SetCurrentRegistry(REGISTRY _selectedRegistry) override;

		void Update(float _dt) override;


		//used internally by Engine Systems

	private:
		entt::registry registry;
		//used when the engine needs to render any debug raycasts, vectors, normals or other data
		entt::registry debugRegistry;
		std::map<std::string, NuttyEntity> trackingMap;
		entt::meta_ctx* meta;

		entt::registry* currentRegistry;
		REGISTRY selectedRegistry;

		std::map<entt::entity,std::unique_ptr<NuttyGameObject>> gameObjects;


	};
}