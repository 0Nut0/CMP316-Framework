#include "PlayerSystem.h"
//#include "Components/PhysicsComponent.h"
//#include "Components/TransformComponent.h"
#include "PrivateInterfaces/INuttyResourceManager.h"
#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "PrivateInterfaces/NuttyITransformer.h"
#include "NuttyPlayerController.h"
namespace Nutty 
{
	NuttyPlayerSystem::NuttyPlayerSystem()
	{

	}
	NuttyPlayerSystem::~NuttyPlayerSystem()
	{

	}
	void NuttyPlayerSystem::Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics , NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem)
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
		//playerControllers.clear();

	}
	void NuttyPlayerSystem::HandleInput()
	{
		/*for (auto& it : playerControllers) 
		{
			it.second->HandleInput();
		}*/
	}
	void NuttyPlayerSystem::Update(float _dt)
	{
		/*for (auto& it : playerControllers) 
		{
			it.second->Update(_dt);
		}*/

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



	//NuttyEntity* NuttyPlayerSystem::CreatePlayerEntity()
	//{
	//	//create and configure a default player entity
	//	//playerEntity = *ecs->Create(_name, true);

	//	NuttyPhysicsComponent* physicsComponent = ecs->AddComponent<NuttyPhysicsComponent>(playerEntity);
	//	NuttyPlayerComponent* player = ecs->AddComponent<NuttyPlayerComponent>(playerEntity);
	//	NuttyTransformComponent* transform = ecs->AddComponent<NuttyTransformComponent>(playerEntity);

	//	//physicsComponent->bodyShape = JPH::EShapeSubType::Box;
	//	//physicsComponent->bodyType = JPH::EBodyType::RigidBody;
	//	//physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
	//	//physicsComponent->motionType = JPH::EMotionType::Kinematic;
	//	//physicsComponent->allowSleeping = false;
	//	//physicsComponent->angularDamping = 0.5f;
	//	//physicsComponent->linearDamping = 0.5f;
	//	//physicsComponent->friction = 0.5f;
	//	//physicsComponent->gravityFactor = 0.25f;
	//	//physicsComponent->inertiaMultiplier = 2.f;
	//	//physicsComponent->mass = 10.f;
	//	//physicsComponent->restitution = 0.0f;
	//	//physicsComponent->layer = ObjectLayers::PLAYER;

	///*	player->Health = _health;
	//	player->moveSpeed = _moveSpeed;
	//	player->jump = true;
	//	player->moveDir = { 0,0,0 };
	//	player->jumpForce = 2000.f;
	//	player->state = PlayerState::ALIVE;*/

	//	//transform->position = _position;
	//	//transform->rotationAngles = _rotation;
	//	//transform->scale = _scale;
	//	//resourceSystem->LoadCube("Cube", playerEntity, false);

	//	//auto camEntity = camSystem->CreateCameraEntity("Camera", 1.f, 0.005f, true);
	//	//auto camT = ecs->GetComponent<Nutty::NuttyTransformComponent>(*camEntity);
	//	//camT->position = { 0,20,0 };
	//	//transformSystem->MakeEntityParentOf(&playerEntity, camEntity);


	//	//physics->CreateBody(playerEntity, 0.1f, ObjectLayers::PLAYER);
	//	//

	//	return &playerEntity;
	//}
	template<typename ControllerType>
	requires std::derived_from<ControllerType, NuttyPlayerController>
	void NuttyPlayerSystem::CreatePlayerControllerInstance(NuttyEntity& _playerEntity)
	{
		//push back a player controller instance and assign its id to the player so the player can access that controllers data, controllers will be handled based on the player GameObject making a call to the system to handleInput passing id of the controller to handle
		//called inside of the player gameobject passing its entity
		
		playerControllers.emplace_back(new ControllerType(input,physics,ecs,&_playerEntity));

	}

	template<typename ControllerType>
	requires std::derived_from<ControllerType, NuttyPlayerController>
	ControllerType* NuttyPlayerSystem::GetPlayerControllerInstance(NuttyEntity& _playerEntity)
	{
		return (ControllerType*)NuttySearchHelper::ControllerBinarySearch(playerControllers,_playerEntity.ent);
	}

	NuttyEntity& NuttyPlayerSystem::GetPlayerEntity()
	{
		return playerEntity;
	}
}