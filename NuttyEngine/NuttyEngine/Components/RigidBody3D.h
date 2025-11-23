
#include "DirectXMath.h"
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyID.h"
#include "Jolt/Physics/EActivation.h"
#include "Jolt/Physics/Body/MotionType.h"
#include "Jolt/Physics/Body/MotionQuality.h"
#include "PhysicsSystem/JPHIMPLS/Layers.h"
namespace Nutty 
{
	enum class BodyType 
	{
		BOX,
		SPHERE,
		
	};
	enum class ColliderType 
	{
		BoxCollider,
		SphereCollider
	};
	//struct to describe bounding box of an object. the jolt body is created by the half extent of this
	
	struct Collider3D 
	{	
		virtual ~Collider3D() = default;
		Collider3D(ColliderType _type, bool _isTrigger) : type(_type), isTrigger(_isTrigger) {}
		bool isTrigger = false;
		ColliderType type;

	};
	
	struct SphereCollider : public Collider3D 
	{
		//will implement later
		SphereCollider() : Collider3D(ColliderType::SphereCollider, false) {}
	};
	
	struct BoxCollider : public Collider3D
	{
		BoxCollider() : Collider3D(ColliderType::BoxCollider, false) {}
		
		float minX;
		float minY;
		float minZ;
	
		float maxX;
		float maxY;
		float maxZ;

		//used to keep the bounding box at the position of the body in case its used after jolt body creation. acts as displacement, add this onto needed values
		//example , minX + displacement = minX at the new position of thebounding box relative to the body
		DirectX::XMFLOAT3 displacement;
		
		//describes the size of the AABB
		DirectX::XMFLOAT3 size;

	};

	//Describes all parameters needed for a jolt body
	struct RigidBody3D 
	{
		JPH::EMotionType motionType;
		JPH::EMotionQuality motionQuality;
		JPH::EActivation initialActivationMode;
		
		bool alive;
		bool allowSleeping;

		float mass;
		float friction;
		float restitution;
		float gravityFactor;
		float maxLinearVelocity;
		float maxAngularVelocity;

		JPH::ObjectLayer layer;
		JPH::BodyID ID;
		BodyType type;


	};
}