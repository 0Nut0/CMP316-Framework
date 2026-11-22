
#pragma once

#include <vector>
#include "glm/glm.hpp"
namespace JPH 
{
	class PhysicsSettings;
	class BodyID;
	using ObjectLayer = unsigned short;


}
namespace Nutty 
{
	struct NuttyPhysicsComponent;
	struct NuttyEntity;
	struct NuttyICollisionHandler;
	struct CollisionLayerData;
	enum class CollisionLayers;
	struct RayCastResult;
	class INuttyPhysics 
	{
	public:
		virtual ~INuttyPhysics() = default;
		virtual void Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints) = 0;
		virtual void Shutdown() = 0;
		virtual void Update(float _dt) = 0;

		virtual void CreateBody(NuttyEntity& _entity, float convexRadius, Nutty::CollisionLayers _layer) = 0;

		virtual void SetCollisionHandler(NuttyICollisionHandler* _handler) = 0;
		
		
		virtual void AddLayer(CollisionLayers _layer, Nutty::CollisionLayerData* _layerData, bool isMovingObject) = 0;
		virtual void AddImpulse(JPH::BodyID& _id, glm::vec3 _impulse) = 0;
		virtual void AddForce(JPH::BodyID& _id, glm::vec3 _force) = 0;

		virtual RayCastResult Raycast(const JPH::BodyID& _id,const glm::vec3& _direction,const glm::vec3& _start, float _distance, Nutty::CollisionLayers _target) = 0;

		virtual void SetLinearVelocity(JPH::BodyID& _id,glm::vec3 _vel) = 0 ;


		virtual float GetGravity() = 0;

	};
}