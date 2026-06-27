#include "NuttyContactListener.h"
#include "Components/CollisionComponent.h"
#include "SharedInterfaces/ICollisionHandler.h"
#include "Systems/ECS/NuttyECS.h"
Nutty::NuttyContactListener::NuttyContactListener(Nutty::NuttyECS* _ecs)
{
	ecs = _ecs;
}

JPH::ValidateResult Nutty::NuttyContactListener::OnContactValidate(const JPH::Body& inBody1, const JPH::Body& inBody2, JPH::RVec3Arg inBaseOffset, const JPH::CollideShapeResult& inCollisionResult)
{
	return JPH::ValidateResult::AcceptAllContactsForThisBodyPair;
}

void Nutty::NuttyContactListener::OnContactAdded(const JPH::Body& inBody1, const JPH::Body& inBody2, const JPH::ContactManifold& inManifold, JPH::ContactSettings& ioSettings)
{
	entt::entity entity1;
	entt::entity entity2;

	entity1 = static_cast<entt::entity>(inBody1.GetUserData());
	entity2 = static_cast<entt::entity>(inBody2.GetUserData());

	//NuttyEntity* nuttyEntity1 = ecs->Registry()->try_get<NuttyEntity>(entity1);
	//NuttyEntity* nuttyEntity2 = ecs->Registry()->try_get<NuttyEntity>(entity2);
	NuttyEntity* nuttyEntity1 = ecs->GetComponent<NuttyEntity>(entity1);
	NuttyEntity* nuttyEntity2 = ecs->GetComponent<NuttyEntity>(entity2);

	handler->OnCollisionEnter(nuttyEntity1, nuttyEntity2);
}

void Nutty::NuttyContactListener::SetCollisionHandler(NuttyICollisionHandler* _handler) 
{
	//set handler and also pass over the ecs
	handler = _handler;
}