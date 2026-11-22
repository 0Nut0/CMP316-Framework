#pragma once
#include "External/entt/entt.hpp"
#include <string>
namespace Nutty 
{
	struct NuttyEntity
	{
		//wraps an entt entity for extra information
		std::string _name;
		entt::entity ent = entt::null;
		bool isValid = false;//will be true when entity is made in ECS
		bool isDebug = false;
		bool transformUpdated = false;
		entt::entity parent = entt::null;
	};

}