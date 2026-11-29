#pragma once
#include "glm/glm.hpp"
#include <limits.h>
#include <Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h>
namespace Nutty 
{
	//bounding volumes use a shrinkwrap method. starting infinitely big and shrinking until it wraps the object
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
		glm::vec3 preScaledSize;
		glm::vec3 centre;
		std::vector<Vertex> asVertices;
		std::vector<uint32_t> indices;
	};
}