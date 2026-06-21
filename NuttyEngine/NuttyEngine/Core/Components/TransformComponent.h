#pragma once
//#include "DirectXMath.h"
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"
#include "Systems/MeshSytem/BoundingBox.h"
namespace Nutty 
{
	struct NuttyTransformComponent 
	{
		glm::vec3 position;
		glm::quat rotation;
		glm::vec3 scale;
		glm::mat4 world;
		glm::vec3 origin;

		glm::vec3 prevPosition;
		glm::quat prevRotation;
		glm::vec3 prevScale;

		Nutty::NuttyBoundingBox boundBox;
	};
}
