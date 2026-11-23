#pragma once
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyType.h"
#include "Jolt/Physics/Body/MotionType.h"
#include "Jolt/Physics/Body/MotionQuality.h"
#include "Jolt/Physics/Collision/Shape/Shape.h"
#include "Jolt/Physics/Collision/ObjectLayer.h"

#include "Collision/CollisionLayers.h"
namespace Nutty 
{
	struct NuttyPhysicsComponent 
	{
		JPH::EBodyType bodyType;
		JPH::EShapeSubType bodyShapeType;
		JPH::EMotionQuality motionQuality;
		JPH::EMotionType motionType;
		float mass;
		float friction;
		float restitution;
		float gravityFactor;
		float inertiaMultiplier;
		float linearDamping;
		float angularDamping;
		float maxLinearVelocity;
		float convexRadius;

		bool applyGyroscopicForce;
		bool allowSleeping;

		JPH::BodyID id;
		Nutty::CollisionLayers collisionLayer;

		JPH::Ref<JPH::Shape> bodyShape;
	};
}