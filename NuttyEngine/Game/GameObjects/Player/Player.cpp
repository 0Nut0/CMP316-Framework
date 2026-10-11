#include "Player.h"
#include "Components/PhysicsComponent.h"
#include "GameComponents/HealthComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "PlayerController/FPSPlayerController.h"
#include "Components/CameraComponent.h"
#include "Systems/PlayerSystem/PlayerSystem.h"

#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"
#include "Collision/CollisionLayers.h"

Player::Player(const std::string& _name, Nutty::NuttySystem* _system) : NuttyGameObject(_system, _name)
{
	
}

Player::~Player()
{

}

void Player::Init()
{

	//create the desired player controller
	controller = system->nutty_playerSystem->CreatePlayerControllerInstance<FPSPlayerController>(entity);
	
	//player setup and component initialisations
	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);

	if (physicsComponent) 
	{
		physicsComponent->bodyShape = JPH::EShapeSubType::Box;
		physicsComponent->bodyType = JPH::EBodyType::RigidBody;
		physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
		physicsComponent->motionType = JPH::EMotionType::Kinematic;
		physicsComponent->allowSleeping = false;
		physicsComponent->angularDamping = 0.f;
		physicsComponent->linearDamping = 0.f;
		physicsComponent->friction = 0.5f;
		physicsComponent->gravityFactor = 0.50f;
		physicsComponent->inertiaMultiplier = 0.f;
		physicsComponent->mass = 10.f;
		physicsComponent->restitution = 0.0f;
		physicsComponent->maxLinearVelocity = 5000.f;



		//define the collision layer data of this object

		Nutty::CollisionLayerData data;

		
		//specifying collision behaviour in order of ObjectLayer : Behaviour agains other objects of that layer : Ignore or overlap or block
		data.IgnoreOverlapBlock[static_cast<size_t>(Nutty::CollisionLayers::PLAYER)] = { false,false,true };
		data.IgnoreOverlapBlock[static_cast<size_t>(Nutty::CollisionLayers::GROUND)] = { false,false,true };


		//passing the data along and specifying the layer of this object
		system->nutty_IPhysics->AddLayer(Nutty::CollisionLayers::PLAYER,&data,true);

		//also pass it along to physics system so it knows what object layer the body has
		physicsComponent->collisionLayer = Nutty::CollisionLayers::PLAYER;


	}
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);


	transformComponent->scale = { 50,500,50 };

	system->nutty_playerSystem->SetPosition({0.f,150.f,0.f}, entity);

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
		//initialise controller parameters. in metres per second for jump and move velocities
		playerController->SetCanMove(true);
		playerController->SetGrounded(false);
		playerController->SetJumpForce(200.f);
		playerController->SetSpeed(100.f);
		playerController->SetSprintSpeed(250.f);
		playerController->SetTerminalSpeed(5000.f);
		playerController->SetAcceleration(0.5f);
		playerController->SetSlideAcceleration(2.5f);
		playerController->SetSlideAngle(25.f);
		playerController->SetSlideSpeed(500.f);
		playerController->SetRequiredSpeedToSlide(240.f);
		playerController->SetSlidingSpeedThreshold(10.f);

		
	}


	//create camera and attach to player

	Nutty::NuttyEntity* playerCamera = system->nutty_ICameraSystem->CreateCameraEntity("PlayerCamera", 1.f, 2.5f, true,false);
	//system->nutty_Transformer->MakeEntityParentOf(playerCamera , &entity);
	system->nutty_Transformer->MakeEntityParentOf(&entity,playerCamera);

	playerController->SetCameraEntity(*playerCamera);

	system->nutty_ResourceManager->LoadCube("PlayerMesh", entity, false);

	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);

	renderInfo->visible = false;

	system->nutty_IPhysics->CreateBody(entity, 0.01f, Nutty::CollisionLayers::PLAYER);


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
	//first apply any delayed data 
	if (!queuedData.dataApplied)
	{
		//system->nutty_playerSystem->SetPosition(queuedData.newPosition + transformComponent->scale/2.f , entity);

		queuedData.dataApplied = true;
	}

	//specific player code for game
	//std::cout << "Player Position : " << transformComponent->position.x << " : X | " << transformComponent->position.y << " y : | " << transformComponent->position.z << " : z |" << std::endl;

}

void Player::OnCollisionEnter(entt::entity _other)
{
	//get physics component of other entity
	Nutty::NuttyPhysicsComponent* physics = system->nutty_ECS->GetComponent<Nutty::NuttyPhysicsComponent>(_other);
	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	//check its object layer
	if (physics->collisionLayer == Nutty::CollisionLayers::GROUND) 
	{
		//make sure the player is grounded 
		Nutty::NuttyTransformComponent* groundTransformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(_other);

		controller->SetGrounded(true);
		controller->SetInJump(false);

		if (groundTransformComponent) 
		{
			queuedData.newPosition = groundTransformComponent->position;
			queuedData.dataApplied = false;
		}
	}
}

glm::vec3 Player::GetVelocity()
{
	return controller->GetVelocity();
}
