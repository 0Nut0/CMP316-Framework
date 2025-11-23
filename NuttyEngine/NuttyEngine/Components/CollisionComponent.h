#pragma once

#include "entt/entt.hpp"
namespace Nutty 
{
	struct CollisionComponent
	{
		entt::entity playerEntity;
		entt::entity CollidedEntity;
	};

}