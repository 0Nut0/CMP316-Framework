
#pragma once
#include "SharedInterfaces/NuttyIECS.h"
namespace Nutty 
{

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
		NuttyEntity* CreateDebugEntity(const std::string& _name);
		NuttyEntity GetEntityByName(const std::string& name) override;
		bool IsValidEntity(NuttyEntity* _ent) override;
		
		void SetCurrentRegistry(REGISTRY _selectedRegistry) override;

		//used internally by Engine Systems

	private:
		entt::registry registry;
		//used when the engine needs to render any debug raycasts, vectors, normals or other data
		entt::registry debugRegistry;
		std::map<std::string, NuttyEntity> trackingMap;
		entt::meta_ctx* meta;

		entt::registry* currentRegistry;
		REGISTRY selectedRegistry;

	};
}