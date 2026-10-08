#include "FPSPlayerController.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Components/CameraComponent.h"
#include "Input/KeyCodes.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm//gtx/compatibility.hpp"
#include "glm/gtx/rotate_vector.hpp"

FPSPlayerController::FPSPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs,Nutty::NuttyEntity* _entity) : Nutty::NuttyPlayerController(_input,_physics,_ecs, _entity)
{
	
}
FPSPlayerController::~FPSPlayerController() 
{
	
}

void FPSPlayerController::Init()
{
	//use ecs to get physics and transform components
	
	moveDir = { 0.f,0.f,0.f };
	inJump = false;
	JumpImpulseAdded = false;
	mass = 0.4f;
	jumpHeight = 500.f;
	calcJumpVel = false;
	velocity = { 0.f,0.f,0.f };
	sprintSpeed = 0.f;
	acceleration = 0.5f;
	groundFriction = 0.9f;
	brakingFriction = 1.f;
	airFriction = 0.0001f;
	maxSpeedY = 200.f;
	lerpFactor = 0.f;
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

		
	//check if moving keys are pressed. accumulate a unit move direction. we dont care about orientation here

		moveDir = { 0.f,0.f,0.f };
		isMoving = false;

		if (input->IsKeyDown(NUTTY_KEYCODE_W)) 
		{
			//moved forward
			moveDir += glm::vec3{ 0.f,0.f,1.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_A))
		{
			//moved left
			moveDir += glm::vec3{ 1.f,0.f,0.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_S))
		{
			//moved back
			moveDir += glm::vec3{ 0.f,0.f,-1.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_D))
		{
			//moved right
			moveDir += glm::vec3{ -1.f,0.f,0.f };
			isMoving = true;
		}

		if (input->IsKeyDown(NUTTY_KEYCODE_LSHIFT)) 
		{
			isSprinting = true;
		}
		else 
		{
			isSprinting = false;
		}

		if (grounded && input->IsKeyDown(NUTTY_KEYCODE_SPACE))
		{
			//jump 
			moveDir += glm::vec3{ 0.f,1.f,0.f };
			grounded = false;
			JumpImpulseAdded = false;
			inJump = true;

		}	


		moveDir = glm::normalize(moveDir);
		
		if (glm::all(glm::isnan(moveDir))) 
		{
			moveDir = { 0.f,0.f,0.f };
			isMoving = false;
		}
		
					
		
}

void FPSPlayerController::Update(float _dt)
{
	//update provided transform based on move direction, speed and if jumping add in jumpforce
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity->ent);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity->ent);
	NuttyCameraComponent* camera = ecs->GetComponent<NuttyCameraComponent>(playerEntity->ent);


	glm::vec3 cameraForward = cameraTransformComponent->forward;
	glm::vec3 cameraRight = cameraTransformComponent->right;
	glm::vec3 up = transformComponent->up;


	//flatten y component of both the right vec and forward vec. we only need the horizontal components for horizontal moving. re-normalize to correct back to unit vectors
	
	cameraForward.y = 0.f;
	cameraRight.y = 0.f;

	cameraForward = glm::normalize(cameraForward);
	cameraRight = glm::normalize(cameraRight);
	
	//calculate velocity. this will be describing the change in velocity for this frame as jolt accumulates the velocity for position calculation intenrally.
	
	//if there was movement this frame then recalculate velocity
	//first find the velocity direction relative to the camera


	glm::vec3 horizontalVel = { 0.f,0.f,0.f };
	if (isMoving) 
	{
		////apply jump velocity if there is any

		//glm::vec3 zVel = (cameraForward * moveDir.z * groundFriction * acceleration);
		//glm::vec3 xVel = (cameraRight * moveDir.x * groundFriction * acceleration);
		//
		////lerp current velocity to the new direction
		//
		//horizontalVel = zVel + xVel;

		//horizontalVel = glm::normalize(horizontalVel);



		////then apply move speed to velocity
		////horizontalVel += acceleration;
		//
		//if (horizontalVel.length() > speed)
		//{
		//	horizontalVel = glm::clamp(horizontalVel, -speed, speed);
		//}
		

		//calculate the new velocity. then lerp the old velocity to the new one.

		//new velocity
		glm::vec3 zVel = (cameraForward * moveDir.z);
		glm::vec3 xVel = (cameraRight * moveDir.x);

		//normalise these direction

		glm::vec3 horizontalVel = zVel + xVel;

		horizontalVel = glm::normalize(horizontalVel);

		if (glm::all(glm::isnan(horizontalVel))) 
		{
			horizontalVel = { 0.f,0.f,0.f };
		}
		//lerp old velocity to new one, lerp performs the change rather than accumulating here
		
		float oldY = velocity.y;
		velocity = glm::lerp(velocity, horizontalVel * speed, (5.0f * dt));	
		velocity.y = oldY;

	


	}
	else 
	{
		//decelerate if not moving
		//velocity.z -= (velocity.z * brakingFriction);
		//velocity.x -= (velocity.x * brakingFriction);
		velocity.x = 0.f;
		velocity.z = 0.f;

	}
	
	if (inJump && !JumpImpulseAdded)
	{
		velocity.y = (up.y * moveDir.y);
		velocity.y += jumpForce;

		JumpImpulseAdded = true;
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
		

	//apply gravity
	if (gravity) 
	{
		velocity.y -= mass * 9.8f;
	}


	//calculate final velocity
	//velocity = {horizontalVel.x,velocity.y,horizontalVel.z};
	/*velocity.x += horizontalVel.x;
	velocity.z += horizontalVel.z;*/

	//lerpFactor += dt;
	//if (lerpFactor > 1.f)
	//	lerpFactor = 0.f;
	//
	//velocity = glm::lerp(velocity, horizontalVel, lerpFactor);

	

	//apply velocity relative to transform vectors
	physics->SetLinearVelocity(physicsComponent->id, velocity);

}

void FPSPlayerController::SetSpeed(float _speed)
{
	speed = _speed;
}

void FPSPlayerController::SetSprintSpeed(float _speed)
{
	sprintSpeed = _speed;
}

void FPSPlayerController::SetMaxSpeedY(float _speed)
{
	maxSpeedY = _speed;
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

void FPSPlayerController::SetBrakingFriction(float _brakingfriction)
{
	brakingFriction = _brakingfriction;
}

void FPSPlayerController::SetAirFriction(float _airfriction)
{
	airFriction = _airfriction;
}

void FPSPlayerController::SetGroundFriction(float _groundFriction)
{
	groundFriction = _groundFriction;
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
