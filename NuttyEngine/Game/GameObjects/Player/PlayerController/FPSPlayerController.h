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

	 void SetSpeed(float _speed);
	 void SetAcceleration(float _accel);

	 void SetSprintSpeed(float _speed);
	 void SetSprintAngle(float _sprintAngle);

	 void SetTerminalSpeed(float _speed);
	 void SetGravity(float _gravity);
	 void SetJumpForce(float _jumpForce);
	 void SetCanMove(bool _move);
	 void SetGrounded(bool _grounded);
	 
	 void SetBrakingFriction(float _friction);
	 void SetAirFriction(float _airfriction);

	 void SetWallrunDetectRange(float _range);
	 void SetWallRunSpeed(float _speed);

	 float GetCurrentSpeed();
	 bool IsSprinting();
	 bool IsWallrunning();



	 void EnableGravity(bool _gravity);
	 void SetInJump(bool _state);
	 void SetGroundYPos(float _groundDist);
private:

	bool IsWithinAngle(glm::vec3& _vec1, glm::vec3& _vec2,float _angle);

	float speed;
	float sprintSpeed;
	float terminalSpeed;
	float acceleration;
	float maxSpeedY;
	float jumpForce;
	float mass;
	float groundYpos;
	float sprintAngle;
	float wallRunDetectRange;
	float wallRunSpeed;

	float brakingFriction;
	float airFriction;
	float gravity;

	bool grounded;
	bool inJump;
	bool canMove;
	bool isMoving;
	bool gravityEnabled;
	bool JumpImpulseAdded;
	bool isSprinting;
	bool checkWallRun;
	bool isWallRunning;

	glm::vec3 moveDir;
	glm::vec3 velocity;
	


	float dt = 1.f / 60.f;
	
};