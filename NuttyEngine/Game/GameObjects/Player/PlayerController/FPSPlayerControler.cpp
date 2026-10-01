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
	jumpHeightReached = false;

	jumpHeight = 1.5f;
	jumpDecayRate =  1.5f;
	calcJumpVel = false;
	velocity = { 0,0,0 };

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

		moveDir.x = 0;
		moveDir.z = 0;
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
			calcJumpVel = true;
			moveDir = glm::vec3{ 0, 1, 0 };

		}
}

void FPSPlayerController::Update(float _dt)
{
	//update provided transform based on move direction, speed and if jumping add in jumpforce
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity->ent);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity->ent);


	//moveDirection = camForward * moveDir.z + camRight * moveDir.x;

	//velocity.y = moveDir.y * -0.5f;//gravity value for now

	//moveDir = (cameraTransformComponent->right * moveDir.x) + (cameraTransformComponent->forward * moveDir.z);
	

	//if (glm::length(moveDir) > 0.0001f)
	//{
	//	moveDir = glm::normalize(moveDir);
	//}
	//else
	//{
	//	moveDir = { 0,moveDir.y,0 };
	//}
	if (isMoving)
	{
		if (glm::length(moveDir) > 0.f)
			moveDir = glm::normalize(moveDir);
		//velocity = (moveDir * speed * 10.f) * _dt;
		velocity.x = (moveDir.x * speed * 10.f) * dt;
		velocity.z = (moveDir.z * speed * 10.f) * dt;
		//std::cout << "Velocity : " << velocity.x << " : X " << velocity.y << " : Y " << velocity.z << " : Z " << std::endl;
	}
	else
	{
		//swap this for deceleration
		velocity.x = 0.f;
		velocity.z = 0.f;

	}


	if (inJump)
	{
		grounded = false;
		gravity = false;

		//apply vertical velocity change in +ve y
		
		
		
		
		//set jump velocity once
		if (calcJumpVel) 
		{
			velocity.y = (moveDir.y * jumpForce) * dt;
			//std::cout << "JumpVel :" << velocity.y <<std::endl;
			calcJumpVel = false;
		}



		//as long as jump vel is > 0 apply decceleration constantly to shrink it
		if (velocity.y > 0) 
		{
			velocity.y -= jumpDecayRate * dt;
		}
		else
		{
			//if velocity.y is ==0
			inJump = false;
			jumpHeightReached = true;
		}

		//if (velocity.y != 0) 
		//{
		//	velocity.y = glm::lerp(velocity, { 0,0,0 }, jumpDecayRate * _dt).y;
		//}
		//check my height from ground position
		//if (transformComponent->position.y >= jumpHeight) 
		//{
		//	//i have reached my jump height
		//	jumpHeightReached = true;
		//	inJump = false;
		//}

		//if (velocity.y <=0.f) 
		//{
		//	//i have reached my jump height
		//	jumpHeightReached = true;
		//	inJump = false;

		//}



	}
	
	
	if(jumpHeightReached)
	{
		//apply gravity
		gravity = true;
		jumpHeightReached = false;
	}
	
	if (grounded) 
	{
		velocity.y = 0.f;
		gravity = false;
	}
	else if(!inJump)
	{
		gravity = true;
	}
	//apply gravity if not grounded
	if (gravity)
	{
		//float gravity = physics->GetGravity();
		//velocity.y -= gravity;
		velocity.y -= 0.3f * dt;
	}




		physics->SetLinearVelocity(physicsComponent->id, velocity);


	//apply velocity relative to transform vectors




	


}

void FPSPlayerController::SetSpeed(float _speed)
{
	speed = _speed;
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

void FPSPlayerController::EnableGravity(bool _gravity)
{
	gravity = _gravity;
}

void FPSPlayerController::SetGroundYPos(float _groundYpos)
{
	groundYpos = _groundYpos;
}
