#include "PlayerSystem.h"
#include "Systems/ECS/NuttyECS.h"
#include "Systems/PhysicsSystem/PhysicsSystem.h"
#include "Systems/TransformSystem/TransformSystem.h"
#include "Components/NuttyPlayerComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Input/Input.h"
namespace Nutty 
{
	NuttyPlayerSystem::NuttyPlayerSystem()
	{

	}
	NuttyPlayerSystem::~NuttyPlayerSystem()
	{

	}
	void NuttyPlayerSystem::Init(NuttyECS* _ecs, NuttyTransformer* _transformSystem, NuttyPhysics* _physics , NuttyInput* _input)
	{
		ecs = _ecs;
		transformSystem = _transformSystem;
		physics = _physics;
		input = _input;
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
			moveDir += glm::vec3{ -1, 0, 0 };
		}
		if (input->IsKeyDown(SDL_SCANCODE_W))
		{
			isMoving = true;
			moveDir += glm::vec3{ 0, 0, 1 };
		}
		if (input->IsKeyDown(SDL_SCANCODE_S))
		{
			isMoving = true;
			moveDir += glm::vec3{ 0, 0, -1 };
		}
		if (input->IsKeyPressed(SDL_SCANCODE_SPACE))
		{
			isMoving = true;
			/*moveDir += glm::vec3{ 0, 1, 0 };*/
			physics->AddImpulse(physicsComponent->id, player->jumpForce * playerTransform->up);
		}
		





	}
	void NuttyPlayerSystem::Update(float _dt)
	{

		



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
	void NuttyPlayerSystem::CreatePlayerEntity(const std::string& _name, float _health, float _moveSpeed)
	{
		//create and configure a default player entity
		playerEntity = *ecs->Create(_name, true);

		NuttyPhysicsComponent* physics = ecs->AddComponent<NuttyPhysicsComponent>(playerEntity);
		NuttyPlayerComponent* player = ecs->AddComponent<NuttyPlayerComponent>(playerEntity);
		NuttyTransformComponent* transform = ecs->AddComponent<NuttyTransformComponent>(playerEntity);

		physics->bodyShape = JPH::EShapeSubType::Box;
		physics->bodyType = JPH::EBodyType::RigidBody;
		physics->motionQuality = JPH::EMotionQuality::Discrete;
		physics->motionType = JPH::EMotionType::Dynamic;
		physics->allowSleeping = false;
		physics->angularDamping = 0.5f;
		physics->linearDamping = 0.5f;
		physics->friction = 0.5f;
		physics->gravityFactor = 0.25f;
		physics->inertiaMultiplier = 2.f;
		physics->mass = 10.f;
		physics->restitution = 0.0f;
		physics->layer = ObjectLayers::PLAYER;

		player->Health = _health;
		player->moveSpeed = _moveSpeed;
		player->jump = true;
		player->moveDir = { 0,0,0 };
		player->jumpForce = 2000.f;
		player->state = PlayerState::ALIVE;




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