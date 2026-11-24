#include "Player.h"
#include "Components/PhysicsComponent.h"
#include "GameComponents/HealthComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "PlayerController/FPSPlayerController.h"
#include "Components/CameraComponent.h"
#include "Systems/PlayerSystem/PlayerSystem.h"

#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"
#include "Collision/CollisionLayers.h"
#include "Systems/PhysicsSystem/RayCastResult.h"
void Player::Init()
{
	//create the desired player controller
	controller = system->nutty_playerSystem->CreatePlayerControllerInstance<FPSPlayerController>(entity);

	//player setup and component initialisations
	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);

	if (physicsComponent)
	{
		physicsComponent->bodyShapeType = JPH::EShapeSubType::Box;
		physicsComponent->bodyType = JPH::EBodyType::RigidBody;
		physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
		physicsComponent->motionType = JPH::EMotionType::Kinematic;
		physicsComponent->allowSleeping = false;
		physicsComponent->angularDamping = 0.f;
		physicsComponent->linearDamping = 0.f;
		physicsComponent->friction = 0.5f;
		physicsComponent->gravityFactor = 0.f;
		physicsComponent->inertiaMultiplier = 0.1f;
		physicsComponent->mass = 10.f;
		physicsComponent->restitution = 0.0f;
		physicsComponent->maxLinearVelocity = 5000.f;
		physicsComponent->collisionLayer = Nutty::CollisionLayers::PLAYER;
		physicsComponent->convexRadius = 0.025f;

	}
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	//transformComponent->scale = { 50,500,50 };
	system->nutty_Transformer->SetEntityScale({ 1,1,1 }, entity);

	system->nutty_playerSystem->SetPosition({0.f,10.f,0.f}, entity);

	if (transformComponent) 
	{
		transformComponent->centreOrigin = false;
	}
	
	HealthComponent* healthComponent = system->nutty_ECS->AddComponent<HealthComponent>(entity);

	if (healthComponent) 
	{
		healthComponent->maxHealth = 100.f;
		healthComponent->currentHealth = 100.f;
	}

	FPSPlayerController* playerController = system->nutty_playerSystem->GetPlayerControllerInstance<FPSPlayerController>(entity);

	if (playerController)
	{
		//initialise controller parameters.
		playerController->SetCanMove(true);
		playerController->SetGrounded(false);
		playerController->SetJumpForce(3.f);
		playerController->SetSpeed(2.f);
		playerController->SetSprintSpeed(3.f);
		playerController->SetTerminalSpeed(30.f);
		playerController->SetWallrunDetectRange(500.f);
		playerController->SetWallRunSpeed(300.f);	
	}

	//create camera and attach to player
	Nutty::NuttyEntity playerCamera = system->nutty_ICameraSystem->CreateCameraEntity("PlayerCamera", 1.f, 2.5f, true,false);
	//system->nutty_Transformer->MakeEntityParentOf(playerCamera , entity);
	system->nutty_Transformer->MakeEntityParentOf(entity,playerCamera);

	playerController->SetCameraEntity(playerCamera);

	//player uses invisible cube mesh just for generating a bounding box and making the player resizeable in physics
	system->nutty_ResourceManager->LoadCube("PlayerMesh", entity, false);

	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);

	renderInfo->visible = false;

	system->nutty_IPhysics->CreateBody(entity);
}

void Player::OnUpdate(float _dt)
{
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);
	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->GetComponent<Nutty::NuttyPhysicsComponent>(entity);
	//raycast to check for ground

	Nutty::RayCastResult res = system->nutty_IPhysics->Raycast(physicsComponent->id, -transformComponent->up, transformComponent->position, 1.f, Nutty::CollisionLayers::GROUND);

	if (res.rayhit) 
	{
		controller->SetGrounded(true);
	}
	else 
	{
		controller->SetGrounded(false);
	}

}

void Player::SetFOV(float _fov)
{

}

void Player::OnCollisionEnter(entt::entity _other)
{
	//get physics component of other entity
	Nutty::NuttyPhysicsComponent* physics = system->nutty_ECS->GetComponent<Nutty::NuttyPhysicsComponent>(_other);
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	//check its object layer
	if (physics->collisionLayer == Nutty::CollisionLayers::GROUND) 
	{
		controller->SetInJump(false);
	}
}

glm::vec3 Player::GetVelocity()
{
	return controller->GetVelocity();
}
