#pragma once
//#include "DirectXMath.h"
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"
#include "Systems/MeshSytem/BoundingBox.h"
namespace Nutty 
{
	struct NuttyTransformComponent 
	{
		glm::vec3 position = glm::vec3{0.f,0.f,0.f};
		glm::vec3 rotationAngles = glm::vec3{0.f,0.f,0.f};
		glm::quat orientation = glm::identity<glm::quat>();
		glm::vec3 scale = glm::vec3{0.f,0.f,0.f};
		glm::mat4 world = glm::mat4{ 0 };
		glm::vec3 origin = glm::vec3{0.f,0.f,0.f};

		glm::vec3 prevPosition = glm::vec3{0.f,0.f,0.f};
		glm::quat prevRotation = glm::identity<glm::quat>();
		glm::vec3 prevScale = glm::vec3{0.f,0.f,0.f};

		Nutty::NuttyBoundingBox boundBox;
	};
}
