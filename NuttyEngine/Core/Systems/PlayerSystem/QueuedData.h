#pragma once
#include "glm/glm.hpp"
namespace Nutty 
{
	//as jolt locks bodies during collision step. any positional changes to bodies must be delayed till after the physics sim step is done. this struct is for holding said data
	//will later implement event system for this 
	struct QueuedPlayerData 
	{
		glm::vec3 newPosition;

		bool dataApplied = true;
	};
}