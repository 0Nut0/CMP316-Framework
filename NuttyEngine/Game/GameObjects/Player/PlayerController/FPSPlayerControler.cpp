#include "FPSPlayerController.h"
#include "Components/PhysicsComponent.h"
#include "Components/TransformComponent.h"
#include "Input/KeyCodes.h"

FPSPlayerController::FPSPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs,Nutty::NuttyEntity* _entity) : Nutty::NuttyPlayerController(_input,_physics,_ecs, _entity)
{
	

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

	if (!physicsComponent || !transformComponent)
			return;


		if (!canMove)
			return;

		glm::vec3 forward = transformComponent->forward;
		glm::vec3 right = transformComponent->right;
		glm::vec3 up = transformComponent->up;
		forward.y = 0;
		right.y = 0;


		bool isMoving = false;
		//calculate combined direction vector based on input
		if (input->IsKeyDown(NUTTY_KEYCODE_A))
		{
			isMoving = true;
			moveDir += glm::vec3{ 1, 0, 0 };
		}
		if (input->IsKeyDown(NUTTY_KEYCODE_D))
		{
			isMoving = true;
			moveDir -= glm::vec3{ 1, 0, 0 };
		}
		if (input->IsKeyDown(NUTTY_KEYCODE_W))
		{
			isMoving = true;
			moveDir += glm::vec3{ 0, 0, 1 };
		}
		if (input->IsKeyDown(NUTTY_KEYCODE_S))
		{
			isMoving = true;
			moveDir -= glm::vec3{ 0, 0, 1 };
		}
		if (grounded && input->IsKeyPressed(NUTTY_KEYCODE_SPACE))
		{
			isMoving = true;
			inJump = true;
			moveDir += glm::vec3{ 0, 1, 0 };
		}
}

void FPSPlayerController::Update(float _dt)
{
	//update provided transform based on move direction, speed and if jumping add in jumpforce
	Nutty::NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(playerEntity->ent);
	Nutty::NuttyTransformComponent* transformComponent = ecs->GetComponent<Nutty::NuttyTransformComponent>(playerEntity->ent);

	


	////apply horizontal changed
	//glm::vec3 horizontalVel = glm::vec3((moveDir.x, 0, moveDir.z) * speed) * _dt;


	////apply vertical changes
	//physics->SetLinearVelocity(physicsComponent->id, horizontalVel);
	////means a jump input was made
	//if (!inJump && moveDir.y >= 1) 
	//{
	//	grounded = false;//stops jump from being spammed

	//	glm::vec3 vertical = glm::vec3(0, ((moveDir.y ) * jumpForce) * _dt, 0);

	//	physics->AddImpulse(physicsComponent->id, vertical);

	//}

	glm::vec3 finalVelocity = glm::vec3(0.f, 0.f, ((moveDir.z * speed) * _dt));


	std::cout << "Velocity : " << finalVelocity.x << " : X " << finalVelocity.y << " : Y " << finalVelocity.z << " : Z " << std::endl;

	physics->SetLinearVelocity(physicsComponent->id,finalVelocity );
	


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
