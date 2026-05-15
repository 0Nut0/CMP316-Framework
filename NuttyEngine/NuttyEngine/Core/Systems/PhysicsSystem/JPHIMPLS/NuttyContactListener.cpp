#include "NuttyContactListener.h"
#include "Systems/ECS/ECS.h"
#include "Components/CollisionComponent.h"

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
	//get the user data from both bodies. this will be the entt entity handle, find out which is the player, and make a collision component

	const JPH::Body* player = nullptr;
	const JPH::Body* other = nullptr;

	//figure out which body is the player
	if (inBody1.GetObjectLayer() == ObjectLayers::PLAYER)
	{
		player = &inBody1;
		other = &inBody2;
	}
	else if (inBody2.GetObjectLayer() == ObjectLayers::PLAYER)
	{
		player = &inBody2;
		other = &inBody1;
	}

	//add collision component to the player. The player system will become the centrepoint of collision handling 
	if (player && other)
	{
		//create and populate collisionComponent on this entity
		entt::entity ent = static_cast<entt::entity>(player->GetUserData());

		ecs->AddComponent<Nutty::CollisionComponent>(ent);

		Nutty::CollisionComponent* coll = ecs->GetComponent<Nutty::CollisionComponent>(ent);

		coll->CollidedEntity = static_cast<entt::entity>(other->GetUserData());
		coll->playerEntity = static_cast<entt::entity>(player->GetUserData());
	}






}

