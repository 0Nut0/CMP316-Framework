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

	 glm::vec3 GetVelocity();

	 void SetWalkSpeed(float _speed);
	 void SetMaxWalkSpeed(float _speed);
	 
	 void SetSprintSpeed(float _speed);
	 void SetTerminalSpeed(float _speed);

	 void SetMaxSpeedY(float _speed);
	 void SetJumpForce(float _jumpForce);
	 void SetCanMove(bool _move);
	 void SetGrounded(bool _grounded);
	 
	 void SetFriction(float _friction);
	 void SetAirFriction(float _airfriction);


	 void EnableGravity(bool _gravity);
	 void SetInJump(bool _state);
	 void SetGroundYPos(float _groundDist);
private:




	float speed;
	float maxSpeed;
	float maxSpeedY;
	float sprintSpeed;
	float terminalSpeed;

	float jumpForce;
	float mass;
	float groundYpos;
	float jumpHeight;
	float friction;
	float airFriction;


	bool isSprinting;
	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravity;
	bool JumpImpulseAdded;

	bool calcJumpVel;

	glm::vec3 moveDir;
	glm::vec3 velocity;



	float dt = 1.f / 60.f;




	
};