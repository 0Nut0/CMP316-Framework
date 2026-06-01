#include "bgfx/bgfx.h"
#include "glm/glm.hpp"
namespace Nutty 
{
	struct Vertex 
	{
		Vertex() : position(0.f,0.f,0.f), normal(0.f,0.f,0.f), colour(0.f, 0.f, 0.f, 0.f), UV(0.f, 0.f)
		{
			
		}
		Vertex(const Vertex& _inVertex) 
		{
			position = _inVertex.position;
			colour = _inVertex.colour;
			UV = _inVertex.UV;
			normal = _inVertex.normal;
		}

		Vertex(glm::vec3 _position,glm::vec3 _normal, glm::vec4 _colour, glm::vec2 _uv) : position(_position), normal(_normal), colour(_colour), UV(UV)
		{

		}
		
		//vertex needs a position, colour, texture coordinate and a vertex layout
		glm::vec3 position;
		glm::vec3 normal;
		glm::vec2 UV;
		glm::vec4 colour;
	
	};
}