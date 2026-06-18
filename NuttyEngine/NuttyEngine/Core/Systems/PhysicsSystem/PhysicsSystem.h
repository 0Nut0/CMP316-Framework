
#pragma once

#include "PrivateInterfaces/INuttyPhysics.h"
#include "External/entt/entt.hpp"
#include "glm/glm.hpp"

namespace JPH 
{
	class TempAllocatorImpl;
	class PhysicsSystem;
	class JobSystem;
	class BodyID;
	class BodyInterface;
}

namespace Nutty
{
	class NuttyBodyActivationListener;
	class NuttyContactListener;
	class BroadPhaseLayerInterface;
	class ObjectVsBroadPhaseLayerFilter;
	class ObjectPairFilter;             

	class NuttyECS;
	
	struct NuttyEntity;
	struct NuttyPhysicsComponent;
	struct NuttyTransformComponent;

	class NuttyPhysics : public INuttyPhysics 
	{
	public:
		NuttyPhysics(NuttyECS* _ecs, size_t _mem);
		~NuttyPhysics();

		void Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints) override;
		void Shutdown() override;

		void Update(float _dt);

		void SetNumCollisionSteps(int _steps);
		//component creation listeners
		
		void CreateBody(NuttyEntity& _entity, glm::vec3 _halfExtent, float _convexRadius, JPH::ObjectLayer _layer) override;
		


	private:
		JPH::TempAllocatorImpl* allocator;
		JPH::PhysicsSystem* system;
		JPH::JobSystem* jobSystem;
		JPH::BodyInterface* bodyInterface;

		NuttyBodyActivationListener* bodyActivationListener;
		NuttyContactListener* contactListener;

		BroadPhaseLayerInterface* IbroadPhaseLayer;
		ObjectVsBroadPhaseLayerFilter* ObjectVsBroadphaseFilter;
		ObjectPairFilter* objectPairFilter;


		NuttyECS* ecs;
		std::map<JPH::BodyID, NuttyEntity> bodyMap;

		float _dt;
		int collisionSteps;
	};
}