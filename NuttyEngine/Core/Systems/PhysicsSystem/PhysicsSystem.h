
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
	class BroadPhaseInterface;
	class ObjectVsBroadPhaseLayerFilter;
	class ObjectPairFilter;             
	class NuttyBroadphaseLayerFilter;
	
	class NuttyGameObjectManager;

	class NuttyBodyFilter;
	class NuttyObjectLayerFilter;

	class NuttyECS;
	class NuttyResourceManager;
	struct NuttyICollisionHandler;

	struct NuttyEntity;
	struct NuttyPhysicsComponent;
	struct NuttyTransformComponent;
	struct CollisionLayerData;
	enum class CollisionLayers;

	class NuttyPhysics : public INuttyPhysics 
	{
	public:
		NuttyPhysics(NuttyECS* _ecs, NuttyResourceManager* _resourceManager, NuttyGameObjectManager* _gameObjectMan ,size_t _mem);
		~NuttyPhysics();

		void Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints) override;
		void Shutdown() override;
		void Reset();
		void Update(float _dt) override;

		//remove this
		void SetCollisionHandler(NuttyICollisionHandler* _handler) override;


		void AddLayer(CollisionLayers _layer, Nutty::CollisionLayerData* _layerData, bool isMovingObject);



		void SetNumCollisionSteps(int _steps);
		
		void CreateBody(NuttyEntity& _entity,float _convexRadius, Nutty::CollisionLayers _layer) override;

		void SetBodyPosition(glm::vec3 _position, NuttyPhysicsComponent* _physicsComp);
		void SetBodyRotation(glm::quat _rotation, NuttyPhysicsComponent* _physicsComp);
		void SetBodyScale(glm::vec3 _scale, NuttyPhysicsComponent* _physicsComp);


		void AddImpulse(JPH::BodyID& _id, glm::vec3 _impulse);
		void AddForce(JPH::BodyID& _id, glm::vec3 _force);
		bool Raycast(glm::vec3 _direction, glm::vec3 _start, glm::vec3 _end, float _distance, JPH::ObjectLayer _target,  NuttyBodyFilter _bodyFilter,  NuttyObjectLayerFilter _objectLayerFilter);
		void SetLinearVelocity(JPH::BodyID& _id,glm::vec3 _vel);
		
		float GetGravity() override;
		


	private:
		JPH::TempAllocatorImpl* allocator;
		JPH::PhysicsSystem* system;
		JPH::JobSystem* jobSystem;
		JPH::BodyInterface* bodyInterface;

		NuttyBodyActivationListener* bodyActivationListener;
		NuttyContactListener* contactListener;
		NuttyBroadphaseLayerFilter* broadPhaseLayerFilter;
		BroadPhaseInterface* broadPhaseInterface;
		ObjectVsBroadPhaseLayerFilter* ObjectVsBroadphaseFilter;
		ObjectPairFilter* objectPairFilter;
		

		NuttyECS* ecs;
		NuttyResourceManager* resourceManager;

		std::map<JPH::BodyID, NuttyEntity> bodyMap;

		float _dt;
		int collisionSteps;
	};
}