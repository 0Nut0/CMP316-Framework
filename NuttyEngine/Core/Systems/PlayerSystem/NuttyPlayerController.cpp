
#include "NuttyPlayerController.h"

namespace Nutty
{
	NuttyPlayerController::NuttyPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs, NuttyEntity* _entity)
	{
		input = _input;
		physics = _physics;
		ecs = _ecs;
		playerEntity = _entity;
	}


	void Nutty::NuttyPlayerController::Init()
	{
	}

	void NuttyPlayerController::HandleInput()
	{
	}

	void NuttyPlayerController::Update(float _dt) 
	{
		//update player transform using player entity to grab transform component	


	//	glm::vec3 forward = playerTransform->forward;
	//	glm::vec3 right = playerTransform->right;
	//	glm::vec3 up = playerTransform->up;

	//	//calculate the weighted sum of the move direction with the forward, right and up vector to get movement relative to the view
	//	moveDirection = (right * moveDirection.x) + (up * moveDirection.y) + (forward * moveDirection.z);

	//	

	//	//normalize final move direction
	//	if (glm::length(moveDirection) > 0.0001f)
	//	{
	//		moveDirection = glm::normalize(moveDirection);
	//	}
	//	else
	//	{
	//		moveDirection = { 0, 0, 0 };
	//	}
	///*	movedir = movedir;*/

	//	glm::vec3 newvel = { 0,0,0 };
	//	
	//	if (isMoving)
	//	{
	//		newvel = moveDirection * speed * _dt;
	//		//call to physics to set velocity
	//	}
	//	physics->SetLinearVelocity(physicsComponent->id, newvel);

	//	std::cout << "\rposition : " << playerTransform->position.x << " | " << playerTransform->position.y << " | " << playerTransform->position.z << std::flush;


	}

	void NuttyPlayerController::SetPlayerEntity(NuttyEntity& _entity)
	{
		playerEntity = &_entity;
	}

	void NuttyPlayerController::SetCameraEntity(NuttyEntity& _entity)
	{
		cameraEntity = &_entity;
	}

	NuttyEntity* NuttyPlayerController::GetPlayerEntity() 
	{
		return playerEntity;
	};


	//void NuttyPlayerController::SetPlayerState(PlayerState _state) 
	//{
	//	state = _state;
	//}

}
