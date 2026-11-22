#include "FPSPlayerController.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Components/CameraComponent.h"
#include "Input/KeyCodes.h"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm//gtx/compatibility.hpp"
#include "glm/gtx/rotate_vector.hpp"

#include "Systems/PhysicsSystem/RayCastResult.h"

FPSPlayerController::~FPSPlayerController() 
{
	
}

void FPSPlayerController::Init()
{
	//use ecs to get physics and transform components
	
	moveDir = { 0.f,0.f,0.f };
	inJump = false;
	JumpImpulseAdded = false;
	mass = 5.f;
	velocity = { 0.f,0.f,0.f };
	sprintSpeed = 0.f;
	acceleration = 0.5f;
	brakingFriction = 0.5f;
	airFriction = 0.0001f;
	maxSpeedY = 200.f;
	sprintAngle = 45.f/1.f;
	wallRunDetectRange = 500.f;
	wallRunSpeed = 200.f;
	checkWallRun = false;
	isWallRunning = false;
}

void FPSPlayerController::HandleInput()
{
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity);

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
			moveDir += glm::vec3{ 0.f,0.f,-1.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_A))
		{
			//moved left
			moveDir += glm::vec3{ -1.f,0.f,0.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_S))
		{
			//moved back
			moveDir += glm::vec3{ 0.f,0.f,1.f };
			isMoving = true;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_D))
		{
			//moved right
			moveDir += glm::vec3{ 1.f,0.f,0.f };
			isMoving = true;
		}

		isSprinting = false;
		if (input->IsKeyDown(NUTTY_KEYCODE_LSHIFT)) 
		{
			isSprinting = true;
		}

		if (grounded && input->IsKeyDown(NUTTY_KEYCODE_SPACE))
		{
			//jump 
			moveDir += glm::vec3{ 0.f,1.f,0.f };
			grounded = false;
			JumpImpulseAdded = false;
			inJump = true;
			//toggle wallrun check
			checkWallRun = true;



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
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity);
	NuttyCameraComponent* camera = ecs->GetComponent<NuttyCameraComponent>(playerEntity);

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


	//perform wall running check. if wallrunning setting isWallrunning to true to be later used in movement code


	Nutty::RayCastResult right;
	Nutty::RayCastResult left;

	if (checkWallRun) //only called when jumping 
	{
		//query physics system with 2 raycasts. one on the left and the other on the right of the player
		right = physics->Raycast(physicsComponent->id,-transformComponent->right, transformComponent->position,wallRunDetectRange, Nutty::CollisionLayers::WALL);
		left = physics->Raycast(physicsComponent->id,transformComponent->right, transformComponent->position,wallRunDetectRange, Nutty::CollisionLayers::WALL);
		
		if (right.rayhit || left.rayhit)
			isWallRunning = true;
		
		checkWallRun = false;
	}




	glm::vec3 horizontalVel = { 0.f,0.f,0.f };
	if (isMoving) 
	{
		//new velocity
		glm::vec3 zVel = (cameraForward * moveDir.z);
		glm::vec3 xVel = (cameraRight * moveDir.x);



		zVel = glm::normalize(zVel);
		xVel = glm::normalize(xVel);

		if (glm::all(glm::isnan(zVel))) 
		{
			zVel = { 0.f,0.f,0.f };
		}

		if (glm::all(glm::isnan(xVel)))
		{
			xVel = { 0.f,0.f,0.f };
		}


		//normalise these direction

		glm::vec3 horizontalVel = zVel + xVel;

		horizontalVel = glm::normalize(horizontalVel);

		if (glm::all(glm::isnan(horizontalVel))) 
		{
			horizontalVel = { 0.f,0.f,0.f };
		}
		
		//lerp old velocity to new one, accumulate small changes instead of slamming the physics engine with a massive change in velocity
		float oldY = velocity.y;
		
		float currentSpeed = speed;
		
		if (isWallRunning) 
		{
			//grab the forward direction of the wall, align our veloocity to it, then perform a raycast into the wall repetedly, when the ray is no longer colliding we have stoped wallrunning.

			Nutty::NuttyEntity* wall;

			if (left.rayhit)
				wall = ecs->GetComponent<Nutty::NuttyEntity>(left.targetEntity);
			else
				wall = ecs->GetComponent<Nutty::NuttyEntity>(right.targetEntity);


			//using target wall entity, get its transform
			Nutty::NuttyTransformComponent* wallTransform = ecs->GetComponent<Nutty::NuttyTransformComponent>(wall->ent);

			//our velocity will be clamped to the forward direction of the wall times a new wallrun speed. no lerping needed here as its single direction rotation will have no effect
			
			velocity = (wallTransform->forward * horizontalVel) * wallRunSpeed * dt;

			//perform confirmation raycast to ensure we are still on the wall
			glm::vec3 castDirection = transformComponent->position - wallTransform->position;

			castDirection = glm::normalize(castDirection);

			Nutty::RayCastResult res = physics->Raycast(physicsComponent->id,castDirection, transformComponent->position, wallRunDetectRange, Nutty::CollisionLayers::WALL);

			//if the ray 
			if (!res.rayhit)
				isWallRunning = false;


			

		}
		else if (isSprinting ) 
		{
			//calculate move direction alignment with forard vector using dot product
			float dot = 0.f;
			float angle = cosf(sprintAngle);

			dot = glm::dot(cameraForward, horizontalVel);


			//if the move directions aligment is within a set angle range then we can apply sprint sprint
			if ((dot <= angle))
			{
				currentSpeed = sprintSpeed;
			}
		}
		
	



		if(!isWallRunning)
			velocity = glm::lerp(velocity, (horizontalVel * currentSpeed), acceleration * dt);

		velocity.y = oldY;


	}
	else 
	{
		//decelerate if not moving
		velocity.z -= (velocity.z * (brakingFriction * dt));
		velocity.x -= (velocity.x * (brakingFriction * dt));
	}
	
	//if jump input made, apply jump impulse along players up vector
	if (inJump && !JumpImpulseAdded)
	{
		velocity.y = (up.y * moveDir.y);
		velocity.y += jumpForce;

		JumpImpulseAdded = true;
	}
	
	
	//if grounded, diable gravity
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
	if (gravity && isWallRunning) 
	{
		//reduce gravity if wallrunning
		velocity.y -= (mass * 9.8f * dt)/100.f;
	}
	else if(gravity)
	{
		velocity.y -= mass * 9.8f * dt;
	}

	//ensure that we have not reached terminal velocity
	velocity.x = glm::clamp(velocity.x, -terminalSpeed, terminalSpeed);
	velocity.y = glm::clamp(velocity.y, -terminalSpeed, terminalSpeed);
	velocity.z = glm::clamp(velocity.z, -terminalSpeed, terminalSpeed);

	//apply velocity relative to transform vectors
	physics->SetLinearVelocity(physicsComponent->id, velocity);

}

bool FPSPlayerController::IsWithinAngle(glm::vec3& _vec1, glm::vec3& _vec2, float _angle)
{
	//checks if 2 vectors are within an angle of eachother
	float dot = 0.f;
	float angle = cosf(_angle);
	dot = glm::dot(_vec1, _vec2);

	//if the move directions aligment is within a set angle range then we can apply sprint sprint
	if ((dot <= angle))
	{
		return true;
	}
	return false;
}

void FPSPlayerController::SetSpeed(float _speed)
{
	speed = _speed;
}

void FPSPlayerController::SetAcceleration(float _accel)
{
	acceleration = _accel;
}

void FPSPlayerController::SetSprintSpeed(float _speed)
{
	sprintSpeed = _speed;
}

void FPSPlayerController::SetSprintAngle(float _sprintAngle)
{
	sprintAngle = _sprintAngle;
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

void FPSPlayerController::SetBrakingFriction(float _brakingfriction)
{
	brakingFriction = _brakingfriction;
}

void FPSPlayerController::SetAirFriction(float _airfriction)
{
	airFriction = _airfriction;
}

void FPSPlayerController::SetWallrunDetectRange(float _range)
{
	wallRunDetectRange = _range;
}

void FPSPlayerController::SetWallRunSpeed(float _speed)
{
	wallRunSpeed = _speed;
}

float FPSPlayerController::GetCurrentSpeed()
{
	if(!glm::all(glm::isnan(velocity)))
		return velocity.length();

	return 0.f;
}

bool FPSPlayerController::IsSprinting()
{
	return isSprinting;
}

bool FPSPlayerController::IsWallrunning()
{
	return isWallRunning;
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
