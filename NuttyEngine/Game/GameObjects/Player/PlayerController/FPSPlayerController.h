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

	 void SetSpeed(float _speed);
	 void SetAcceleration(float _accel);

	 void SetSprintSpeed(float _speed);
	 void SetSprintAngle(float _sprintAngle);

	 void SetTerminalSpeed(float _speed);

	 void SetJumpForce(float _jumpForce);
	 void SetCanMove(bool _move);
	 void SetGrounded(bool _grounded);
	 
	 void SetBrakingFriction(float _friction);
	 void SetAirFriction(float _airfriction);




	 void EnableGravity(bool _gravity);
	 void SetInJump(bool _state);
	 void SetGroundYPos(float _groundDist);
private:

	float speed;
	float sprintSpeed;
	float terminalSpeed;
	float acceleration;
	float maxSpeedY;
	float jumpForce;
	float mass;
	float groundYpos;
	float sprintAngle;

	float brakingFriction;
	float airFriction;

	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravity;
	bool JumpImpulseAdded;
	bool isSprinting;

	glm::vec3 moveDir;
	glm::vec3 velocity;
	


	float dt = 1.f / 60.f;
	
};