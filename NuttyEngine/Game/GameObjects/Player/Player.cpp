#include "Player.h"
#include "Components/PhysicsComponent.h"
#include "GameComponents/HealthComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "PlayerController/FPSPlayerController.h"
#include "Components/CameraComponent.h"
#include "Systems/PlayerSystem/PlayerSystem.h"


Player::Player(const std::string& _name, Nutty::NuttySystem* _system) : NuttyGameObject(_system, _name)
{
	
}

Player::~Player()
{

}

void Player::Init()
{
	//create the desired player controller
	system->nutty_playerSystem->CreatePlayerControllerInstance<FPSPlayerController>(entity);
	
	//player setup and component initialisations
	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);

	if (physicsComponent) 
	{
		physicsComponent->bodyShape = JPH::EShapeSubType::Box;
		physicsComponent->bodyType = JPH::EBodyType::RigidBody;
		physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
		physicsComponent->motionType = JPH::EMotionType::Kinematic;
		physicsComponent->allowSleeping = false;
		physicsComponent->angularDamping = 0.5f;
		physicsComponent->linearDamping = 0.5f;
		physicsComponent->friction = 0.5f;
		physicsComponent->gravityFactor = 0.25f;
		physicsComponent->inertiaMultiplier = 2.f;
		physicsComponent->mass = 10.f;
		physicsComponent->restitution = 0.0f;
		physicsComponent->layer = ObjectLayers::PLAYER;
	}
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);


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
		playerController->SetCanMove(true);
		playerController->SetGrounded(false);
		playerController->SetJumpForce(20.f);//in newtons
		playerController->SetSpeed(1000.f);//in units per second

		Nutty::NuttyEntity* cameraEntity = system->nutty_ICameraSystem->GetActiveCameraEntity();
		playerController->SetCameraEntity(*cameraEntity);
	}


	//create camera and attach to player

	Nutty::NuttyEntity* playerCamera = system->nutty_ICameraSystem->CreateCameraEntity("PlayerCamera", 1.f, 0.01f, true);
	system->nutty_Transformer->MakeEntityParentOf(&entity, playerCamera);


	system->nutty_ResourceManager->LoadCube("PlayerMesh", entity, false);

	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);

	renderInfo->visible = false;

	system->nutty_IPhysics->CreateBody(entity, 0.01f, ObjectLayers::PLAYER);


	//transform->position = _position;
	//transform->rotationAngles = _rotation;
	//transform->scale = _scale;
	//resourceSystem->LoadCube("Cube", playerEntity, false);

	//auto camEntity = camSystem->CreateCameraEntity("Camera", 1.f, 0.005f, true);
	//auto camT = ecs->GetComponent<Nutty::NuttyTransformComponent>(*camEntity);
	//camT->position = { 0,20,0 };
	//transformSystem->MakeEntityParentOf(&playerEntity, camEntity);


	//physics->CreateBody(playerEntity, 0.1f, ObjectLayers::PLAYER);
	//




}

void Player::OnUpdate(float _dt)
{
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	//specific player code for game
	//std::cout << "Player Position : " << transformComponent->position.x << " : X | " << transformComponent->position.y << " y : | " << transformComponent->position.z << " : z |" << std::endl;

}

void Player::OnCollisionEnter(entt::entity _other)
{
	//get physics component of other entity
	Nutty::NuttyPhysicsComponent* physics = system->nutty_ECS->GetComponent<Nutty::NuttyPhysicsComponent>(_other);

	//check its object layer
	if (physics->layer == ObjectLayers::GROUND) 
	{
		//make sure the player is grounded 
		FPSPlayerController* controller = system->nutty_playerSystem->GetPlayerControllerInstance<FPSPlayerController>(entity);

		controller->SetGrounded(true);
	}
}
