
#include "NuttyPlayerController.h"

#include "PrivateInterfaces/IInput.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include"Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "SDL3/SDL_scancode.h"
#include <iostream>

#include "PlayerState.h"
#include "SharedInterfaces/NuttyIECS.h"

namespace Nutty
{
	


	void Nutty::NuttyPlayerController::Init(NuttyIInput* _input, INuttyPhysics* _physics, INuttyECS* _ecs)
	{
		input = _input;
		physics = _physics;
		ecs = _ecs;

	/*	playerTransform = ecs->GetComponent<NuttyTransformComponent>(playerEntity);
		physicsComponent = ecs->GetComponent<NuttyPhysicsComponent>(playerEntity);*/


	}

	void NuttyPlayerController::HandleInput()
	{


		//if (!physicsComponent || !playerTransform)
		//	return;


		//if (!canMove)
		//	return;

		//glm::vec3 forward = playerTransform->forward;
		//glm::vec3 right = playerTransform->right;
		//glm::vec3 up = playerTransform->up;
		//forward.y = 0;
		//right.y = 0;

		//glm::vec3 moveDir = { 0,0,0 };

		//bool isMoving = false;
		////calculate combined direction vector based on input
		//if (input->IsKeyDown(SDL_SCANCODE_A))
		//{
		//	isMoving = true;
		//	moveDir += glm::vec3{ 1, 0, 0 };
		//}
		//if (input->IsKeyDown(SDL_SCANCODE_D))
		//{
		//	isMoving = true;
		//	moveDir -= glm::vec3{ 1, 0, 0 };
		//}
		//if (input->IsKeyDown(SDL_SCANCODE_W))
		//{
		//	isMoving = true;
		//	moveDir += glm::vec3{ 0, 0, 1 };
		//}
		//if (input->IsKeyDown(SDL_SCANCODE_S))
		//{
		//	isMoving = true;
		//	moveDir -= glm::vec3{ 0, 0, 1 };
		//}
		//if (input->IsKeyPressed(SDL_SCANCODE_SPACE))
		//{
		//	isMoving = true;
		//	/*moveDir += glm::vec3{ 0, 1, 0 };*/
		//	physics->AddImpulse(physicsComponent->id, jumpForce * playerTransform->up);
		//}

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
		playerEntity = _entity;
	}

	//void NuttyPlayerController::SetPlayerState(PlayerState _state) 
	//{
	//	state = _state;
	//}

}
