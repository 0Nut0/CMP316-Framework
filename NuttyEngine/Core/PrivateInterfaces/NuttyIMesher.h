
#pragma once
#include "External/entt/entt.hpp"
#include <optional>
namespace Nutty 
{
	class MeshComponent;
	class MeshModelComponent;
	//mesh interface tobe passed to the game
	class NuttyIMesher
	{
	public:
		virtual void CreateMesh(entt::registry* _reg) = 0;
		//virtual void CreateModel(MeshComponent* _meshComp, std::string _location, bool _flipV) = 0;
		virtual ~NuttyIMesher() {};
	};
}