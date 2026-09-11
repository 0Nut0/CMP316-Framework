#include "PlayerSystem.h"
#include "Systems/ECS/NuttyECS.h"
#include "Systems/PhysicsSystem/PhysicsSystem.h"
#include "Systems/TransformSystem/TransformSystem.h"
#include "Components/NuttyPlayerComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Input/Input.h"
#include "ResourceManager/ResourceManager.h"
#include "Systems/CameraSystem/CameraSystem.h"
namespace Nutty 
{
	NuttyPlayerSystem::NuttyPlayerSystem()
	{

	}
	NuttyPlayerSystem::~NuttyPlayerSystem()
	{

	}
	void NuttyPlayerSystem::Init(NuttyECS* _ecs, NuttyTransformer* _transformSystem, NuttyPhysics* _physics , NuttyInput* _input, NuttyResourceManager* _resourceSystem, NuttyCameraSystem* _cameraSystem)
	{
		ecs = _ecs;
		transformSystem = _transformSystem;
		physics = _physics;
		input = _input;
		resourceSystem = _resourceSystem;
		camSystem = _cameraSystem;
	}
	void NuttyPlayerSystem::Shutdown()
	{


	}
	void NuttyPlayerSystem::HandleInput(float _dt)
	{
		//track inputs, create a move direction vector and save to player component
		NuttyPlayerComponent* player = ecs->GetComponent<NuttyPlayerComponent>(playerEntity);
		NuttyTransformComponent* playerTransform = ecs->GetComponent<NuttyTransformComponent>(playerEntity);
		NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<NuttyPhysicsComponent>(playerEntity);


		if (!player || !physicsComponent || !playerTransform)
			return;


		if (!player->canMove)
			return;

		glm::vec3 forward = playerTransform->forward;
		glm::vec3 right = playerTransform->right;
		glm::vec3 up = playerTransform->up;
		forward.y = 0;
		right.y = 0;

		glm::vec3 moveDir = { 0,0,0 };

		bool isMoving = false;
		//calculate combined direction vector based on input
		if (input->IsKeyDown(SDL_SCANCODE_A))
		{
			isMoving = true;
			moveDir += glm::vec3{ 1, 0, 0 };
		}
		if (input->IsKeyDown(SDL_SCANCODE_D))
		{
			isMoving = true;
			moveDir -= glm::vec3{ 1, 0, 0 };
		}
		if (input->IsKeyDown(SDL_SCANCODE_W))
		{
			isMoving = true;
			moveDir += glm::vec3{ 0, 0, 1 };
		}
		if (input->IsKeyDown(SDL_SCANCODE_S))
		{
			isMoving = true;
			moveDir -= glm::vec3{ 0, 0, 1 };
		}
		if (input->IsKeyPressed(SDL_SCANCODE_SPACE))
		{
			isMoving = true;
			/*moveDir += glm::vec3{ 0, 1, 0 };*/
			physics->AddImpulse(physicsComponent->id, player->jumpForce * playerTransform->up);
		}
		



		//calculate the weighted sum of the move direction with the forward, right and up vector to get movement relative to the view
		moveDir = (right * moveDir.x) + (up * moveDir.y) + (forward * moveDir.z);

		//normalize final move direction
		if (glm::length(moveDir) > 0.0001f)
		{
			moveDir = glm::normalize(moveDir);
		}
		else
		{
			moveDir = { 0, 0, 0 };
		}
		player->moveDir = moveDir;

		glm::vec3 newVel = { 0,0,0 };
		
		if (isMoving)
		{
			newVel = moveDir * player->moveSpeed * _dt;
			//call to physics to set velocity
		}
		physics->SetLinearVelocity(physicsComponent->id, newVel);

		std::cout << "\rPosition : " << playerTransform->position.x << " | " << playerTransform->position.y << " | " << playerTransform->position.z << std::flush;





	}
	void NuttyPlayerSystem::Update(float _dt)
	{
		//apply gravity and comunicate to physics
		
		glm::vec3 newRot = camSystem->GetCamRotation();
		SetRotation({ 0,newRot.y,0 });
		


	}
	void NuttyPlayerSystem::SetPosition(glm::vec3 _position)
	{
		transformSystem->SetEntityPosition(_position, playerEntity);
	}
	void NuttyPlayerSystem::SetRotation(glm::vec3 _rotation)
	{
		transformSystem->SetEntityRotation(_rotation, playerEntity);
	}
	void NuttyPlayerSystem::SetScale(glm::vec3 _scale)
	{
		transformSystem->SetEntityScale(_scale, playerEntity);
	}
	NuttyEntity* NuttyPlayerSystem::CreatePlayerEntity(const std::string& _name, float _health, float _moveSpeed, glm::vec3 _position, glm::vec3 _rotation , glm::vec3 _scale)
	{
		//create and configure a default player entity
		playerEntity = *ecs->Create(_name, true);

		NuttyPhysicsComponent* physicsComponent = ecs->AddComponent<NuttyPhysicsComponent>(playerEntity);
		NuttyPlayerComponent* player = ecs->AddComponent<NuttyPlayerComponent>(playerEntity);
		NuttyTransformComponent* transform = ecs->AddComponent<NuttyTransformComponent>(playerEntity);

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

		player->Health = _health;
		player->moveSpeed = _moveSpeed;
		player->jump = true;
		player->moveDir = { 0,0,0 };
		player->jumpForce = 2000.f;
		player->state = PlayerState::ALIVE;

		transform->position = _position;
		transform->rotationAngles = _rotation;
		transform->scale = _scale;
		resourceSystem->LoadCube("Cube", playerEntity, false);

		auto camEntity = camSystem->CreateCameraEntity("Camera", 1.f, 0.005f, true);
		auto camT = ecs->GetComponent<Nutty::NuttyTransformComponent>(*camEntity);
		camT->position = { 0,20,0 };
		transformSystem->MakeEntityParentOf(&playerEntity, camEntity);


		physics->CreateBody(playerEntity, 0.1f, ObjectLayers::PLAYER);
		

		return &playerEntity;
	}
	void NuttyPlayerSystem::SetPlayerState(PlayerState _state)
	{
		NuttyPlayerComponent* player = ecs->GetComponent<NuttyPlayerComponent>(playerEntity);

		if (player)
			player->state = _state;
	}
	NuttyEntity& NuttyPlayerSystem::GetPlayerEntity()
	{
		return playerEntity;
	}
}