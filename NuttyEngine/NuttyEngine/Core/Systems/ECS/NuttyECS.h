
#pragma once
#include "SharedInterfaces/NuttyIECS.h"
namespace Nutty 
{
	class NuttyECS : public INuttyECS 
	{
	public:
		NuttyECS();
		~NuttyECS();

		void Init();
		void Shutdown();
		void Clear() override;

		entt::registry* Registry() override;
		entt::meta_ctx* GetMetaContext() override;


		NuttyEntity* Create(const std::string& _name, bool isRenderable) override;
		
		NuttyEntity GetEntityByName(const std::string& name) override;
		bool IsValidEntity(NuttyEntity* _ent) override;
		void ECSAddComponent(NuttyEntity _entity, entt::type_info _info) override;
		void* ECSGetComponent(NuttyEntity _entity, entt::type_info _info) override;
		void ECSAddComponent(entt::entity _entity, entt::type_info _info) override;
		void* ECSGetComponent(entt::entity _entity, entt::type_info _info) override;

	private:
		entt::registry registry;
		std::map<std::string, NuttyEntity> trackingMap;
		entt::meta_ctx* meta;
	};
}