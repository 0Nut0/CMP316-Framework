//#pragma once
//
//#include "INuttyPhysics.h"
//#include "RigidBody3D.h"
//#include "JPHIMPLS/NuttyBodyActivationListener.h"
//#include "JPHIMPLS/NuttyContactListener.h"
//#include "Jolt/RegisterTypes.h"
//#include "JPHIMPLS/BphaseLayer.h"
//#include "Jolt/Physics/PhysicsSettings.h"
//#include "entt/entt.hpp"
//
//namespace Nutty
//{
//	struct BoxCollider;
//	struct SphereCollider;
//	struct RigidBody3D;
//	struct TransformComponent;
//	class NuttyECS;
//	class NuttyBodyActivationListener;
//	class NuttyContactListener;
//
//	//PhysicsSystem using joltPhysics, Slightly more optimised than the Jolt system Made in CMP208
//	class NuttyPhysics : public INuttyPhysics 
//	{
//	public:
//
//		NuttyPhysics(NuttyECS* _ecs, JPH::PhysicsSettings _worldSettings);
//		~NuttyPhysics();
//
//		void Init(JPH::uint _maxBodies, JPH::uint _maxBodyMutexes, JPH::uint _maxBodyPairs, JPH::uint _maxContactConstraints) override;
//		void Reset() override;
//		void Update();
//		void GetBody() override;
//		//entt listeners for body creation/deletion
//
//		//set the custom contact listener (Game specific)
//		void SetContactListener(NuttyContactListener* _contactListener);
//
//	private:
//		
//		static void OnRigidBody3DConstruct(entt::registry& _reg, entt::entity _entity);
//		static void OnRigidBody3DDestruct(entt::registry& _reg, entt::entity _entity);
//		
//		static void AddBoxBody(RigidBody3D* _bod, BoxCollider* _collider, TransformComponent* _transform, entt::entity _entity);
//		static void AddSphereBody(RigidBody3D* _bod, SphereCollider* _collider, entt::entity _entity);
//
//		
//		static void RemoveBody(JPH::BodyID _id);
//
//
//
//
//		//jolt variables
//		inline static std::unique_ptr<JPH::PhysicsSystem> system;
//		std::unique_ptr<JPH::TempAllocatorImpl> tempAllocator;
//		std::unique_ptr<JPH::JobSystem> jobSystem;
//		std::unique_ptr<NuttyBodyActivationListener> activationListener;
//		std::unique_ptr<NuttyContactListener> contactListener;
//		std::unique_ptr<Nutty::BroadPhaseLayerInterface> bpInterface;
//		std::unique_ptr<Nutty::ObjectVsBroadPhaseLayerFilter>objectVsBroadPhaseInterface;
//		std::unique_ptr<Nutty::ObjectPairFilter> objectPairInterface;
//
//	private:
//
//		int collisionSteps = 1.f;
//		float deltaTime = 1/60.f;//this will be a fixed value for stability
//
//		NuttyECS* ecs;
//		
//
//		
//
//
//
//
//	};
//}

#pragma once

#include "PrivateInterfaces/INuttyPhysics.h"
#include "External/entt/entt.hpp"

namespace JPH 
{
	class TempAllocatorImpl;
	class PhysicsSystem;
	class JobSystem;
	class BodyID;
	class PhysicsSettings;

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

	class NuttyPhysics : public INuttyPhysics 
	{
	public:
		NuttyPhysics(NuttyECS* _ecs, JPH::PhysicsSettings& _settings);
		~NuttyPhysics();

		void Init(JPH::uint _maxBodies, JPH::uint _maxBodyMutexes, JPH::uint _maxBodyPairs, JPH::uint _maxContactConstraints) override;
		void Shutdown() override;


		//component creation listeners
		static void OnRigidBody3DConstruct(entt::registry& _reg, entt::entity _entity);
		static void OnRigidBody3DDestruct(entt::registry& _reg, entt::entity _entity);
		
		


	private:
		JPH::TempAllocatorImpl* allocator;
		JPH::PhysicsSystem* system;
		JPH::JobSystem* jobSystem;


		NuttyBodyActivationListener* bodyActivationListener;
		NuttyContactListener* contactListener;

		BroadPhaseLayerInterface* IbroadPhaseLayer;
		ObjectVsBroadPhaseLayerFilter* ObjectVsBroadphaseFilter;
		ObjectPairFilter* objectPairFilter;


		std::map<JPH::BodyID, NuttyEntity> bodyMap;
	};
}