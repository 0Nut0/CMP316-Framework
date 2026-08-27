#pragma once
#include <string>
#include "External/entt/entt.hpp"
namespace Nutty 
{
	class NuttyGameObject;

	struct INuttyGameObjectManager 
	{
		virtual NuttyGameObject* CreateObject(std::string _name, bool _isRenderable) = 0;
		virtual NuttyGameObject* GetGameObject(entt::entity _entity) = 0;
		virtual ~INuttyGameObjectManager() = default;
	};
}