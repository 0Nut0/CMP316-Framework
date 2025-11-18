#pragma once

//#include "INuttyPhysics.h"
//#include "Jolt/Jolt.h"
//#include "Jolt/Physics/PhysicsSystem.h"
//#include "ECS.h"
//#include "JPHIMPLS/BodyActivationListener.h" 
//namespace Nutty
//{
//	//PhysicsSystem using joltPhysics, Slightly more optimised than the Jolt system Made in CMP208
//	class NuttyPhysics : INuttyPhysics 
//	{
//	public:
//
//		NuttyPhysics(NuttyECS _ecs);
//		~NuttyPhysics();
//
//		void Init() override;
//		void Shutdown() override;
//
//		void AddBody(RigidBody3D& _bod) override;
//
//		void RemoveBody(RigidBody3D& _bod) override;
//
//		void BatchAddBodies(std::vector<RigidBody3D>& _bodies) override;
//
//		void Update();
//
//	private:
//
//		//jolt variables
//		std::unique_ptr<JPH::PhysicsSystem> system;
//		std::unique_ptr<JPH::ContactListener> contactListener;
//		std::unique_ptr<JPH::JPHBodyListener> bodyActivationListener;
//		std::unique_ptr<JPH::JobSystem> jobSystem;
//		std::unique_ptr<JPH::TempAllocator> tempAllocator;
//
//
//		//body Creation Functions
//		void CreateBoxBody();
//		void CreateSphereBody();
//		
//
//
//
//	private:
//
//		int step;
//		int collisionSteps;
//		float deltaTime;//this will be a fixed value for stability
//
//
//
//	};
//}