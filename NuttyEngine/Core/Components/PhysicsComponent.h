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
		JPH::EBodyType bodyType;//Physics body type. Can be rigid Body or soft body
		JPH::EShapeSubType bodyShapeType;//The shape of the body, can be Box or Sphere for now
		JPH::EMotionQuality motionQuality;//Can be discrete or linear cast. descrete is standars and linear cast is jolts form of Continous Collision Detection (CCD)
		JPH::EMotionType motionType;//The motion type of the body, can be Kinematic, Dynamic or static. Kinematic means the body is only effected by velocity, Dynamic is forces and static doesnt move
		float mass;					//how heavy the body is
		float friction;				//how much friction is on the body. Higher means less sliding. Both colliding bodies will need friction as jolt takes average sum for total friction
		float restitution;			//how bouncy the object is. higher means bouncier
		float gravityFactor;		//factor of gravity effect on the body. Higher means more effect from gravity
		float inertiaMultiplier;	//multiplier to a body's inertia. higher means more inertia on the body
		float linearDamping;		//damping applied to linear velocity (slows down)
		float angularDamping;		//damping applied to angular velocity (slows down)
		float maxLinearVelocity;	//max velocity in a linear x y or z direction
		float convexRadius;			//radius of inner physics collider jolt uses in case outer mesh colision fails
		float radius;				//only if the body is a sphere

		bool applyGyroscopicForce; // rotational forces can be applies
		bool allowSleeping;		   //if enabled the physics system will put the body to sleep if it is not interacted with for a while

		JPH::BodyID id;				//the id of the body in simulation space
		Nutty::CollisionLayers collisionLayer;//the collision layer associated with the body

		JPH::Ref<JPH::Shape> bodyShape;//shape reference stored here as if the shape is scaled this gets updated instead of making a new shape
	};
}