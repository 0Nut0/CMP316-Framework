#include "NuttyContactListener.h"
#include "Components/CollisionComponent.h"
#include "SharedInterfaces/ICollisionHandler.h"
#include "Systems/ECS/NuttyECS.h"
#include "Systems/GameObjectManager/GameObject.h"
#include "Systems/GameObjectManager/GameObjectManager.h"

#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/BroadphaseInterface.h"

Nutty::NuttyContactListener::NuttyContactListener(NuttyECS* _ecs,NuttyGameObjectManager* _gameObjectManager)
{
	gameObjectManager = _gameObjectManager;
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

	NuttyGameObject* obj1 = gameObjectManager->GetGameObject<NuttyGameObject>(entity1);
	NuttyGameObject* obj2 = gameObjectManager->GetGameObject<NuttyGameObject>(entity2);

	obj1->OnCollisionEnter(entity2);
	obj2->OnCollisionEnter(entity1);

	
}

void Nutty::NuttyContactListener::SetCollisionHandler(NuttyICollisionHandler* _handler) 
{
	//set handler and also pass over the ecs
	handler = _handler;
}

void Nutty::NuttyContactListener::SetBroadPhaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}
