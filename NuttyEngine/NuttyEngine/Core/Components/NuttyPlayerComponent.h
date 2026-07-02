#pragma once
#include "glm/glm.hpp"
namespace Nutty 
{
	struct NuttyPlayerComponent 
	{
		glm::vec3 moveDir;
		float moveSpeed;
		float Health;
		bool jump;

	};
}