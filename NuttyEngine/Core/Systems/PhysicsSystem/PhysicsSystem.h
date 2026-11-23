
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
	class BroadPhaseLayer;
	
}

namespace Nutty
{
	class NuttyBodyActivationListener;
	class NuttyContactListener;
	class BroadPhaseInterface;
	class ObjectVsBroadPhaseLayerFilter;
	class ObjectPairFilter;             
	class BroadphaseLayerFilter;
	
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

		void AddObjectPairFilterTableEntry(CollisionLayers _layer1, CollisionLayers _layer2,bool _canCollide);

		void AddObjectVsBroadPhaseLayerTableEntry(CollisionLayers _layer1, JPH::BroadPhaseLayer _layer2 ,bool _canCollide);

		void AddBroadPhaseLayerMapping(CollisionLayers _objectLayer, JPH::BroadPhaseLayer _bLayer);

		void UpdateAgainstComponent(NuttyEntity& _entity);

		void OptimiseBroadPhase();

		void SetNumCollisionSteps(int _steps);
		
		void CreateBody(NuttyEntity& _entity) override;

		void SetBodyPosition(glm::vec3 _position, NuttyEntity& _entity);
		void SetBodyRotation(glm::quat _rotation, NuttyEntity& _entity);
		void SetBodyScale(glm::vec3 _scale, NuttyEntity& _entity);


		void AddImpulse(JPH::BodyID& _id, glm::vec3 _impulse);
		void AddForce(JPH::BodyID& _id, glm::vec3 _force);
		RayCastResult Raycast(const JPH::BodyID& _caster,const glm::vec3& _direction, const glm::vec3& _start, float _distance, Nutty::CollisionLayers _target) override;
		void SetLinearVelocity(JPH::BodyID& _id,glm::vec3 _vel);
		
		void SetGravity(glm::vec3 _gravity) override;
		float GetGravity() override;
		


	private:
		JPH::TempAllocatorImpl* allocator;
		JPH::PhysicsSystem* system;
		JPH::JobSystem* jobSystem;
		JPH::BodyInterface* bodyInterface;

		NuttyBodyActivationListener* bodyActivationListener;
		NuttyContactListener* contactListener;
		BroadphaseLayerFilter* broadPhaseLayerFilter;
		BroadPhaseInterface* broadPhaseInterface;
		ObjectVsBroadPhaseLayerFilter* ObjectVsBroadphaseFilter;
		ObjectPairFilter* objectPairFilter;
		

		NuttyECS* ecs;
		NuttyResourceManager* resourceManager;

		std::map<JPH::BodyID, NuttyEntity> bodyMap;

		glm::vec3 gravity;
		float dt;
		int collisionSteps;
	};
}