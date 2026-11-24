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
		CamRotationToggled = false;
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
		NuttyTransformComponent* cameraTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);

		//when e is hit, capture the mouse delta
	
		if (!cameraTransform)
			return;

		if (nutty_Input->IsKeyPressed(SDL_SCANCODE_E))
		{
			CamRotationToggled = !CamRotationToggled;
			nutty_Input->EnableRelativeMouseMode(CamRotationToggled);
			

		}


		if (activeCam->freeCamMode)
		{
			glm::vec3 forward = cameraTransform->forward;
			glm::vec3 right = cameraTransform->right;
			glm::vec3 up = cameraTransform->up;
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
				cameraTransform->position += activeCam->moveDir * (activeCam->moveSpeed * _dt);
				


			//std::cout << "\rPosition : " << cameraTransform->position.x << " | " << cameraTransform->position.y << " | " << cameraTransform->position.z << std::flush;


		}


	}

	void NuttyCameraSystem::Update(float _dt)
	{
		//using the input axis values from the mouse. update the cameras up forward and right vector. then recalculate its view matrix

		NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera);
		NuttyTransformComponent* cameraTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);
		if (!activeCam)
			return;

		float dt = 1.f / 60.f;

		if (CamRotationToggled)
		{
			//use mouse deltas and update camera view matrix

			float mouseDeltaX = nutty_Input->GetRelativeMousePositionX();
			float mouseDeltaY = nutty_Input->GetRelativeMousePositionY();

			//accumulate delta rotation with sensitivity
			cameraTransform->rotationAngles.x += glm::radians((mouseDeltaY * activeCam->sensitivity) * dt);
			cameraTransform->rotationAngles.y += glm::radians((mouseDeltaX * activeCam->sensitivity) * dt);

			//cameraTransform->rotationAngles.x = 0.f;
			//cameraTransform->rotationAngles.y = 45.f;


			
			//clamp pitch to prevent gimbal lock
			cameraTransform->rotationAngles.x = glm::clamp(cameraTransform->rotationAngles.x,  glm::radians(- 88.f),glm::radians( 88.f));
			
			if (cameraTransform->rotationAngles.y > glm::radians(360.f) || cameraTransform->rotationAngles.y < glm::radians(-360.f))
			{
				cameraTransform->rotationAngles.y = 0.f;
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

	void NuttyCameraSystem::SetFOV(float _fov, NuttyEntity& _camera)
	{
		NuttyCameraComponent* cameraComponent = nutty_ECS->GetComponent<NuttyCameraComponent>(_camera);

		if (cameraComponent) 
		{
			cameraComponent->fov = _fov;
		}
	}

	//helper for quickly making a camera
	NuttyEntity NuttyCameraSystem::CreateCameraEntity(std::string _name, float moveSpeed, float sensitivity,bool _makeActive, bool _freeCamMode)
	{
		//make a default camera entity
		NuttyEntity camera = nutty_ECS->Create(_name,false);
		NuttyCameraComponent* cameraData = nutty_ECS->AddComponent<NuttyCameraComponent>(camera);
		NuttyTransformComponent* cameraTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(camera);
		
		cameraData->freeCamMode = _freeCamMode;
		cameraData->isActive = _makeActive;
		cameraData->moveSpeed = moveSpeed;
		cameraData->sensitivity = sensitivity;
	
		cameraTransform->position = { 0,0,0 };
		cameraTransform->scale = { 1,1,1 };
		cameraTransform->isCamera = true;

		//cameraData->perspectiveProjectionMat = glm::perspective(glm::radians(45.f), n_renderWidth / n_renderHeight, nearPlane, farPlane);
		//cameraData->orthoProjectionMat = glm::ortho(0.f, io->DisplaySize.x, io->DisplaySize.y, 0.f, -1.f, 1.f);

		if (_makeActive)
			activeCamera = camera;

		return camera;
	}

	NuttyEntity* NuttyCameraSystem::GetActiveCameraEntity()
	{
		return &activeCamera;
	}

	glm::mat4 NuttyCameraSystem::GetViewMatrix()
	{
		//get active cameras view matrix and return it
	/*	NuttyCameraComponent* activeCam = nutty_ECS->GetComponent<NuttyCameraComponent>(activeCamera.ent);*/

		NuttyTransformComponent* activeCamTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);

		if (activeCamTransform)
			return activeCamTransform->view;


		return glm::identity<glm::mat4>();
	}
	glm::mat4 NuttyCameraSystem::GetViewMatrixNoPosition()
	{
		NuttyTransformComponent* activeCamTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);

		if (activeCamTransform)
			return activeCamTransform->viewNoPosition;


		return glm::identity<glm::mat4>();

	}
	glm::vec3 NuttyCameraSystem::GetCamPosition()
	{
		NuttyTransformComponent* activeCamTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);

		if (activeCamTransform)
			return activeCamTransform->position;


		return glm::vec3();
	}
	glm::vec3 NuttyCameraSystem:: GetCamRotation()
	{
		NuttyTransformComponent* activeCamTransform = nutty_ECS->GetComponent<NuttyTransformComponent>(activeCamera);

		if(activeCamTransform)
			return activeCamTransform->rotationAngles;

		return glm::vec3();
	}
}
