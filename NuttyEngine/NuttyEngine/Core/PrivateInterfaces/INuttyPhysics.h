
#pragma once

#include <vector>
#include "glm/glm.hpp"
namespace JPH 
{
	class PhysicsSettings;
	using ObjectLayer = unsigned short;

}
namespace Nutty 
{
	struct NuttyPhysicsComponent;
	struct NuttyEntity;
	class INuttyPhysics 
	{
	public:
		virtual ~INuttyPhysics() = default;
		virtual void Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints) = 0;
		virtual void Shutdown() = 0;
		virtual void CreateBody(NuttyEntity& _entity, glm::vec3 _halfExtent, float convexRadius, JPH::ObjectLayer _layer) = 0;


	};
}