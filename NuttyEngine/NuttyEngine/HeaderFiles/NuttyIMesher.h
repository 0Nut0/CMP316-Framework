#include "MeshComponent.h"
#include "entt/entt.hpp"
namespace Nutty 
{
	
	//mesh interface tobe passed to the game
	class NuttyIMesher
	{
	public:
		virtual void CreateMesh(entt::registry* _reg) = 0;
		
		
	};
}