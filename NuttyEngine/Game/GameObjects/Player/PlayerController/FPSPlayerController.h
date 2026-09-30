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
	 void EnableGravity(bool _gravity);

	 void SetGroundYPos(float _groundDist);


private:

	float speed;
	float jumpForce;
	float jumpDecayRate;
	float groundYpos;
	float jumpHeight;
	

	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravity;
	bool jumpHeightReached;

	bool calcJumpVel;

	glm::vec3 moveDir;
	glm::vec3 velocity;

	float dt = 1.f / 60.f;




	
};