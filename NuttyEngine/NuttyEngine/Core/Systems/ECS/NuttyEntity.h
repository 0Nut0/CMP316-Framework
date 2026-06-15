#pragma once

namespace Nutty 
{
	struct NuttyEntity
	{
		//wraps an entt entity for extra information
		std::string _name;
		entt::entity ent;
	};

}