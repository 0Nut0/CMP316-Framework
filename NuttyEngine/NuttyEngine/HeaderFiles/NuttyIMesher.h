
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
		virtual void CreateModel(MeshComponent* _meshComp, wchar_t* _location, bool _flipV) = 0;
		
	};
}