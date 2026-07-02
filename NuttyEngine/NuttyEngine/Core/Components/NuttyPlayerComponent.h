#pragma once
#include "glm/glm.hpp"

#include "PlayerState.h"



namespace Nutty 
{
	struct NuttyPlayerComponent 
	{
		glm::vec3 moveDir;
		float moveSpeed;
		float Health;
		float jumpForce;
		bool jump;

		PlayerState state;
	};
}