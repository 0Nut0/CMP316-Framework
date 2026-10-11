#pragma once

#include "systems/PlayerSystem/NuttyPlayerController.h"




class FPSPlayerController : public Nutty::NuttyPlayerController
{
public:

	//inherits all constructors for the player controller class, meaning i dont need to write boilerPlate code 
	using NuttyPlayerController::NuttyPlayerController;

	//FPSPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics,Nutty::NuttyITransformer* _transformer, Nutty::INuttyECS* _ecs, Nutty::NuttyEntity* _entity);
	~FPSPlayerController();

	 void Init() override;
	 void HandleInput() override;
	 void Update(float _dt) override;

	 glm::vec3 GetVelocity();

	 //setter functions for Movement parameters
	 void SetSpeed(float _speed);
	 void SetAcceleration(float _accel);

	 void SetSprintSpeed(float _speed);
	 void SetSprintAngle(float _sprintAngle);

	 void SetSlideSpeed(float _speed);
	 void SetSlideAngle(float _sprintAngle);
	 void SetSlideAcceleration(float _sprintAngle);
	 void SetRequiredSpeedToSlide(float _speed);
	 void SetSlidingSpeedThreshold(float _speed);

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

	bool IsWithinAngle(glm::vec3& _vec1, glm::vec3& _vec2,float _angle);

	float speed;
	float sprintSpeed;
	float slideSpeed;
	float requiredSpeedToSlide;
	float terminalSpeed;
	float acceleration;
	float slidingAcceleration;
	float maxSpeedY;
	float jumpForce;
	float mass;
	float groundYpos;
	float sprintAngle;
	float slideAngle;
	float slidingSpeedThreshold;

	float brakingFriction;
	float airFriction;

	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravity;
	bool JumpImpulseAdded;
	bool isSprinting;
	bool isSliding;
	bool slideBoostApplied;
	

	glm::vec3 moveDir;
	glm::vec3 velocity;
	


	float dt = 1.f / 60.f;
	
};