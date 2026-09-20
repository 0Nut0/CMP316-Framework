#include "FPSPlayerController.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Components/CameraComponent.h"
#include "Input/KeyCodes.h"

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

		glm::vec3 forward = transformComponent->forward;
		glm::vec3 right = transformComponent->right;
		glm::vec3 up = transformComponent->up;
		forward.y = 0;
		right.y = 0;

		moveDir = { 0,0,0 };
		isMoving = false;
		//calculate combined direction vector based on input
		if (input->IsKeyDown(NUTTY_KEYCODE_A))
		{
			isMoving = true;
			moveDir += cameraTransformComponent->right;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_D))
		{
			isMoving = true;
			moveDir += -cameraTransformComponent->right;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_W))
		{
			isMoving = true;
			moveDir += cameraTransformComponent->forward;

		}
		if (input->IsKeyDown(NUTTY_KEYCODE_S))
		{
			isMoving = true;
			moveDir += -cameraTransformComponent->forward;

		}
		if (grounded && input->IsKeyPressed(NUTTY_KEYCODE_SPACE))
		{
			isMoving = true;
			inJump = true;
			moveDir += glm::vec3{ 0, -1, 0 };
		}
}

void FPSPlayerController::Update(float _dt)
{
	//update provided transform based on move direction, speed and if jumping add in jumpforce
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* cameraTransformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(cameraEntity->ent);
	
	
	//moveDirection = camForward * moveDir.z + camRight * moveDir.x;

	//velocity.y = moveDir.y * -0.5f;//gravity value for now

	//moveDir = (cameraTransformComponent->right * moveDir.x) + (cameraTransformComponent->forward * moveDir.z);

	moveDir.y = 0.f;
		
	if (glm::length(moveDir) >0.0001f)
	{
		moveDir = glm::normalize(moveDir);
	}
	else
	{
		moveDir = { 0,0,0 };
	}

	if (isMoving) 
	{
		velocity = (moveDir * speed * 10.f)  * _dt;
		//std::cout << "Velocity : " << velocity.x << " : X " << velocity.y << " : Y " << velocity.z << " : Z " << std::endl;
	}
	else 
	{
		//swap this for deceleration
		velocity.x = 0.f;
		velocity.z = 0.f;
	}

	//apply gravity if not grounded
	if (!grounded)
	{
		//float gravity = physics->GetGravity();
		//velocity.y -= gravity;
		velocity.y -= 0.01f;
	}


	physics->SetLinearVelocity(physicsComponent->id,velocity);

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
