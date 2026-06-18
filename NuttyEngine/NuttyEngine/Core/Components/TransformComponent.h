#pragma once
//#include "DirectXMath.h"
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"
namespace Nutty 
{
	struct NuttyTransformComponent 
	{
		glm::vec3 position;
		glm::quat rotation;
		glm::vec3 scale;
		glm::mat4 world;
	};
}
