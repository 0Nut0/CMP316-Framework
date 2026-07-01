#include "CameraSystem.h"
#include <iostream>
#include "Systems/ECS/NuttyECS.h"
#include "Components/TransformComponent.h"
#include "Input/Input.h"
#include "glm/gtc/matrix_transform.hpp"
namespace Nutty 
{
	NuttyCameraSystem::NuttyCameraSystem(NuttyECS* _nutty_ECS, NuttyInput* _nutty_Input)
	{
		nutty_ECS = _nutty_ECS;
		nutty_Input = _nutty_Input;
		freeCamToggled = false;
	}

	NuttyCameraSystem::~NuttyCameraSystem()
	{

	}

	void NuttyCameraSystem::Init()
	{

	}
	void NuttyCameraSystem::HandleInput(float _dt)
	{
		//handle camera mouse input and locomotion
		//NuttyCameraComponent* activeCam = nutty_ECS->Registry()->try_get<NuttyCameraComponent>(activeCamera.ent);
		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);

		//when e is hit, capture the mouse delta
	
		if (nutty_Input->IsKeyPressed(SDL_SCANCODE_E))
		{
			freeCamToggled = !freeCamToggled;
			nutty_Input->EnableRelativeMouseMode(freeCamToggled);
			

		}


		if (freeCamToggled)
		{
			glm::vec3 forward = activeCam->forward;
			glm::vec3 right = activeCam->right;
			glm::vec3 up = activeCam->up;
			forward.y = 0;
			right.y = 0;

			glm::vec3 moveDir = { 0,0,0 };

			bool isMoving = false;
			//calculate combined direction vector based on input
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_A)) 
			{
				isMoving = true;
				moveDir += glm::vec3{1, 0, 0};
			}
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_D))
			{
				isMoving = true;
				moveDir += glm::vec3{-1, 0, 0 };
			}
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_W))
			{
				isMoving = true;
				moveDir += glm::vec3{ 0, 0, 1 };
			}
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_S))
			{
				isMoving = true;
				moveDir += glm::vec3{ 0, 0, -1 };
			}
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_SPACE))
			{
				isMoving = true;
				moveDir += glm::vec3{ 0, 1, 0 };
			}
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_LSHIFT))
			{
				isMoving = true;
				moveDir += glm::vec3{ 0, -1, 0 };
			}



			if (moveDir.x < 0 && isMoving) 
			{
				float j = 1;
			}

				//calculate the weighted sum of the move direction with the forward, right and up vector to get movement relative to the view
				moveDir = (right * moveDir.x) + (up * moveDir.y) + (forward * moveDir.z);

				//normalize final move direction
				if (glm::length(moveDir) > 0.0001f) 
				{
					moveDir = glm::normalize(moveDir);
				}
				else 
				{
					moveDir = {0, 0, 0};
				}
				activeCam->moveDir = moveDir;

				if(isMoving)
					activeCam->position += (activeCam->moveDir * activeCam->moveSpeed) * _dt;
				


				std::cout << "\rPosition : " << activeCam->position.x << " | " << activeCam->position.y << " | " << activeCam->position.z << std::flush;


		}


	}

	void NuttyCameraSystem::Update(float dt)
	{
		//using the input axis values from the mouse. update the cameras up forward and right vector. then recalculate its view matrix

		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);

		
		if (freeCamToggled) 
		{
			

			//use mouse deltas and update camera view matrix

			float mouseDeltaX = nutty_Input->GetRelativeMousePositionX();
			float mouseDeltaY = nutty_Input->GetRelativeMousePositionY();

			if (activeCam)
			{
				//accumulate delta rotation with sensitivity
				activeCam->rotation.x += -mouseDeltaY * activeCam->sensitivity;
				activeCam->rotation.y -= mouseDeltaX * activeCam->sensitivity;
			
				//clamp pitch to prevent gimbal lock
				activeCam->rotation.x = glm::clamp(activeCam->rotation.x, glm::radians( -88.f), glm::radians(88.f));
		
				glm::vec3 forward;

				//calculate forward vector componenets and calculate right vector using vector cross product
				forward.x = -sin(activeCam->rotation.y) * cos(activeCam->rotation.x);
				forward.y = sin(activeCam->rotation.x);
				forward.z = cos(activeCam->rotation.y) * cos(activeCam->rotation.x);

				forward = glm::normalize(forward);

				glm::vec3 right = glm::cross(forward, activeCam->up);

				forward = glm::normalize(forward);


				//save vectors back to the camera
				activeCam->forward = forward;
				activeCam->right = right;

				//construct view matrix
				activeCam->view = glm::lookAtLH(activeCam->position,activeCam->position + activeCam->forward, activeCam->up);
			}



			//reset delta positions to prevent spinning
			nutty_Input->SetRelativeMousePositions(0, 0);


		}
	}

	void NuttyCameraSystem::SetCamera(NuttyEntity&  _entity)
	{
		//disable current active camera and set the new one as active
		activeCamera = _entity;
	}

	void NuttyCameraSystem::SetFreeCamera(bool _state)
	{
		//get the active camera component and set it to free cam mode

		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);

		
		if (activeCam)
			activeCam->freeCamMode = _state;
	}

	NuttyEntity* NuttyCameraSystem::GetActiveCameraEntity()
	{
		return &activeCamera;
	}

	glm::mat4 NuttyCameraSystem::GetViewMatrix()
	{
		//get active cameras view matrix and return it
		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);

		if (activeCam)
			return activeCam->view;


		return glm::identity<glm::mat4>();
	}
	glm::vec3 NuttyCameraSystem::GetCamPosition()
	{
		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);

		if (activeCam)
			return activeCam->position;


		return glm::vec3();
	}
}
