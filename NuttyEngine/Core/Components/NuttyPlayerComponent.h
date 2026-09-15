#pragma once
#include "glm/glm.hpp"

#include "Systems/PlayerSystem/PlayerState.h"



namespace Nutty 
{
	struct HealthComponent 
	{
		float currentHealth;
		float maxHealth;
	};
}