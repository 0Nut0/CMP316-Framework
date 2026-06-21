#pragma once
#include "glm/glm.hpp"
#include <limits.h>
namespace Nutty 
{
	//https://cppreference.com/cpp/types/numeric_limits
	struct NuttyBoundingBox 
	{
		float maxX = (std::numeric_limits<float>::min)();
		float maxY = (std::numeric_limits<float>::min)();
		float maxZ = (std::numeric_limits<float>::min)();
		float minX = (std::numeric_limits<float>::max)();
		float minY = (std::numeric_limits<float>::max)();
		float minZ = (std::numeric_limits<float>::max)();

		glm::vec3 size;
	};
}