#pragma once

#include "systems/PlayerSystem/NuttyPlayerController.h"




class FPSPlayerController : public Nutty::NuttyPlayerController
{
public:
	FPSPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs, Nutty::NuttyEntity* _entity);
	~FPSPlayerController();

	 void Init() override;
	 void HandleInput() override;
	 void Update(float _dt) override;



	 void SetSpeed(float _speed);
	 void SetJumpForce(float _jumpForce);
	 void SetCanMove(bool _move);
	 void SetGrounded(bool _grounded);

private:

	float speed;
	float jumpForce;

	bool grounded;
	bool inJump;
	bool canMove;
	glm::vec3 moveDir;
	

	Nutty::NuttyPhysicsComponent* physicsComponent;
	Nutty::NuttyTransformComponent* transformComponent;



	
};