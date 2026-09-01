#pragma once
#include "External/entt/entt.hpp"

namespace Nutty 
{
	struct INuttyApp 
	{
		virtual void Init(entt::meta_ctx* _meta) = 0;
		virtual void Shutdown() = 0;

		virtual ~INuttyApp() = default;
	};
}