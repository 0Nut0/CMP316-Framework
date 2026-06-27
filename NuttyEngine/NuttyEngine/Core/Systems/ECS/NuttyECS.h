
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

		NuttyEntity Create(const char* _name, bool isRenderable) override;

		void ECSAddComponent(NuttyEntity _entity, entt::type_info _info) override;
		void* ECSGetComponent(NuttyEntity _entity, entt::type_info _info) override;
		void ECSAddComponent(entt::entity _entity, entt::type_info _info) override;
		void* ECSGetComponent(entt::entity _entity, entt::type_info _info) override;

	private:
		entt::registry registry;
		std::map<std::string, NuttyEntity> trackingMap;
	};
}