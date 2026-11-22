#pragma once
#include "External/entt/entt.hpp"

namespace Nutty
{
	struct RayCastResult
	{
		entt::entity targetEntity = entt::null;
		bool rayhit = false;
	};
}