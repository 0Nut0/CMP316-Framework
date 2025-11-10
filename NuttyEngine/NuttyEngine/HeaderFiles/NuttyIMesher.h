
#pragma once
#include "entt/entt.hpp"
namespace Nutty 
{
	class MeshComponent;
	//mesh interface tobe passed to the game
	class NuttyIMesher
	{
	public:
		virtual void CreateMesh(entt::registry* _reg) = 0;
		
		
	};
}