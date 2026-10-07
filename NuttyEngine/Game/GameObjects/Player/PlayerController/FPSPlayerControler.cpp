#include "FPSPlayerController.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Components/CameraComponent.h"
#include "Input/KeyCodes.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm//gtx/compatibility.hpp"


FPSPlayerController::FPSPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs,Nutty::NuttyEntity* _entity) : Nutty::NuttyPlayerController(_input,_physics,_ecs, _entity)
{
	
	velocity = { 0.f,0.f,0.f };
}
FPSPlayerController::~FPSPlayerController() 
{
	
}

void FPSPlayerController::Init()
{
	//use ecs to get physics and transform components
	
	moveDir = { 0,0,0 };
	inJump = false;
	JumpImpulseAdded = false;

	jumpHeight = 500.f;
	mass =  5.f;
	calcJumpVel = false;
	velocity = { 0,0,0 };
	maxSpeed = 0.f;
	friction = 0.009f;
	airFriction = 0.0001f;
	maxSpeedY = 200.f;
	sprintSpeed = 0.f;
	terminalSpeed = 0.f;

	isSprinting = false;

}

void FPSPlayerController::HandleInput()
{
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity->ent);

	if (!physicsComponent || !transformComponent)
			return;


		if (!canMove)
			return;

		glm::vec3 forward = cameraTransformComponent->forward;
		glm::vec3 right = cameraTransformComponent->right;
		glm::vec3 up = cameraTransformComponent->up;
		forward.y = 0;
		right.y = 0;

		moveDir = { 0,0,0 };
		isMoving = false;
		//calculate combined direction vector based on input
		if (input->IsKeyDown(NUTTY_KEYCODE_A))
		{
			isMoving = true;
			moveDir += right;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_D))
		{
			isMoving = true;
			moveDir += -right;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_W))
		{
			isMoving = true;
			moveDir += forward;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_S))
		{
			isMoving = true;
			moveDir += -forward;

		}
		if ((grounded && input->IsKeyPressed(NUTTY_KEYCODE_SPACE)) && !inJump)
		{
			isMoving = true;
			inJump = true;
			grounded = false;
			JumpImpulseAdded = false;
			moveDir.y = 0;
			moveDir += glm::vec3{ 0, 1, 0 };

		}

		if (input->IsKeyDown(NUTTY_KEYCODE_LSHIFT)) 
		{
			isSprinting = true;
		}
		else 
		{
			isSprinting = false;
		}

}

void FPSPlayerController::Update(float _dt)
{
	//update provided transform based on move direction, speed and if jumping add in jumpforce
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity->ent);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity->ent);


	//dont want to normalise y axis. needs to be seperate from horizontal moving
	float y = moveDir.y;

	if (glm::length(moveDir) > 0.0001f)
		moveDir = glm::normalize(moveDir);

	moveDir.y = y;

	if (isMoving)
	{

		if (isSprinting) 
		{
			//increase velocity to sprint speed if sprinting
			velocity.x += (moveDir.x * sprintSpeed ) * dt;
			velocity.z += (moveDir.z * sprintSpeed) * dt;

			velocity.x = glm::clamp<float>(velocity.x, -sprintSpeed, sprintSpeed);
			velocity.z = glm::clamp<float>(velocity.z, -sprintSpeed, sprintSpeed);


		}
		else 
		{
			//apply walk speed to velocity by default
			velocity.x += (moveDir.x * speed) * dt;
			velocity.z += (moveDir.z * speed) * dt;
			
			velocity.x = glm::clamp<float>(velocity.x, -speed, speed);
			velocity.z = glm::clamp<float>(velocity.z, -speed, speed);
			


		}

	}
		
	//for safety clamp speed to an absolute maximum
	//velocity.x = glm::clamp<float>(velocity.x, -terminalSpeed, terminalSpeed);
	//velocity.z = glm::clamp<float>(velocity.z, -terminalSpeed, terminalSpeed);
	velocity.y = glm::clamp<float>(velocity.y, -terminalSpeed, terminalSpeed);


	if (grounded) 
	{
		velocity.x -= (velocity.x * friction);
		velocity.z -= (velocity.z * friction);
	}
	else //if jumping we want to use a different friction and max speed entirely
	{

		velocity.x -= (velocity.x * airFriction);
		velocity.z -= (velocity.z * airFriction);
	}
	
	if (inJump && !JumpImpulseAdded)
	{
		JumpImpulseAdded = true;
		velocity.y += (moveDir.y * jumpForce) * dt;
	}
	
	
	if (grounded) 
	{
		velocity.y = 0.f;
		gravity = false;
	}
	else
	{
		gravity = true;
	}
	//apply gravity if not grounded
	
	
	
	if (gravity)
	{
		//float gravity = physics->GetGravity();
		//velocity.y -= gravity;
		velocity.y -=  mass * (9.8f * dt);
	}




	physics->SetLinearVelocity(physicsComponent->id, velocity);


	//apply velocity relative to transform vectors




	


}

void FPSPlayerController::SetWalkSpeed(float _speed)
{
	speed = _speed;
}

void FPSPlayerController::SetMaxWalkSpeed(float _speed)
{
	maxSpeed = _speed;
}

void FPSPlayerController::SetMaxSpeedY(float _speed)
{
	maxSpeedY = _speed;
}

void FPSPlayerController::SetSprintSpeed(float _speed)
{
	sprintSpeed = _speed;
}

void FPSPlayerController::SetTerminalSpeed(float _speed)
{
	terminalSpeed = _speed;
}

void FPSPlayerController::SetJumpForce(float _jumpForce)
{
	jumpForce = _jumpForce;

}

void FPSPlayerController::SetCanMove(bool _move)
{
	canMove = _move;
}

void FPSPlayerController::SetGrounded(bool _grounded)
{
	grounded = _grounded;
}

void FPSPlayerController::SetFriction(float _friction)
{
}

void FPSPlayerController::SetAirFriction(float _airfriction)
{
}

void FPSPlayerController::EnableGravity(bool _gravity)
{
	gravity = _gravity;
}

void FPSPlayerController::SetInJump(bool _state)
{
	inJump = _state;
}

void FPSPlayerController::SetGroundYPos(float _groundYpos)
{
	groundYpos = _groundYpos;
}
glm::vec3 FPSPlayerController::GetVelocity() 
{
	return velocity;
}
