#pragma once
#include "glm/glm.hpp"

#include "Systems/PlayerSystem/PlayerState.h"



namespace Nutty 
{
	struct NuttyPlayerComponent 
	{
		float Health;
		bool jump;
		float jumpForce;
		glm::vec3 moveDir;
		float moveSpeed;
		PlayerState state;
		bool canMove;
	};
}