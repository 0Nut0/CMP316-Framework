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
	 void SetSprintSpeed(float _speed);
	 void SetMaxSpeedY(float _speed);
	 
	 void SetJumpForce(float _jumpForce);
	 void SetCanMove(bool _move);
	 void SetGrounded(bool _grounded);
	 
	 void SetBrakingFriction(float _friction);
	 void SetAirFriction(float _airfriction);
	 void SetGroundFriction(float _groundFriction);

	 void EnableGravity(bool _gravity);
	 void SetInJump(bool _state);
	 void SetGroundYPos(float _groundDist);
private:

	float speed;
	float acceleration;
	float sprintSpeed;
	float maxSpeedY;
	float jumpForce;
	float mass;
	float groundYpos;
	float jumpHeight;
	
	float brakingFriction;
	float airFriction;
	float groundFriction;

	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravity;
	bool JumpImpulseAdded;
	bool isSprinting;



	bool calcJumpVel;

	glm::vec3 moveDir;
	glm::vec3 velocity;
	float lerpFactor;


	float dt = 1.f / 60.f;
	
};