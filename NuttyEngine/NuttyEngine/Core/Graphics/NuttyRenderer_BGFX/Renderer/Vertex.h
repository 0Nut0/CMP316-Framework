#include "bgfx/bgfx.h"
#include "glm/glm.hpp"
namespace Nutty 
{
	struct Vertex 
	{
		Vertex() position(0.f, 0.f, 0.f), colur(1.f, 1.f, 1.f, 1.f), UV(0.f, 0.f) 
		{
		
		}

		Vertex(Vertex& _inVertex) 
		{
			this = _inVertex;
		}

		Vertex(glm::vec3 _position, glm::vec3 _colour, glm::vec2 _uv) position(_positon), colur(_colour), UV(UV) 
		{

		}
		
		//vertex needs a position, colour, texture coordinate and a vertex layout
		glm::vec3 position;
		glm::vec4 colour;
		glm::vec2 UV;
	
	};
}