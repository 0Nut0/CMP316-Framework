#pragma once
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Collision/ContactListener.h"
#include "Jolt/Physics/Body/Body.h"
#include "Layers.h"



namespace Nutty 
{
	class NuttyECS;
	class NuttyGameObjectManager;
	struct NuttyICollisionHandler;
	class BroadPhaseInterface;

	class NuttyContactListener : public JPH::ContactListener 
	{
	public:

		NuttyContactListener(Nutty::NuttyECS* _ecs, NuttyGameObjectManager* gameObjectManager);

		virtual JPH::ValidateResult OnContactValidate(const JPH::Body& inBody1, const JPH::Body& inBody2, JPH::RVec3Arg inBaseOffset, const JPH::CollideShapeResult& inCollisionResult) override;

		virtual void OnContactAdded(const JPH::Body& inBody1, const JPH::Body& inBody2, const JPH::ContactManifold& inManifold, JPH::ContactSettings& ioSettings) override;

		void SetCollisionHandler(NuttyICollisionHandler* _handler);

		void SetBroadPhaseInterface(BroadPhaseInterface* _interface);
	private:
		Nutty::NuttyECS* ecs;
		NuttyGameObjectManager* gameObjectManager;
		NuttyICollisionHandler* handler;

		BroadPhaseInterface* broadPhaseInterface;
	};

}


