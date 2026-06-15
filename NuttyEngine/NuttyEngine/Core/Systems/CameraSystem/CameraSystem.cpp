#include "CameraSystem.h"
#include <iostream>
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Input/Input.h"
namespace Nutty 
{
	NuttyCameraSystem::NuttyCameraSystem(NuttyECS* _nutty_ECS, NuttyInput* _nutty_Input)
	{
		nutty_ECS = _nutty_ECS;
		nutty_Input = _nutty_Input;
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
	}

	void NuttyCameraSystem::Update(float dt)
	{
		if (!activeCamera)
			return;
		//using the input axis values from the mouse. update the cameras up forward and right vector. then recalculate its view matrix

		







	}


	void NuttyCameraSystem::SetCamera(NuttyEntity*  _entity)
	{
		//disable current active camera and set the new one as active
		NuttyCameraComponent* activeCam = nutty_ECS->Registry()->try_get<NuttyCameraComponent>(activeCamera->ent);

		if (activeCam)
			activeCam->isActive = false;
	
		NuttyCameraComponent* newCam = nutty_ECS->Registry()->try_get<NuttyCameraComponent>(_entity->ent);

		if (newCam)
			newCam->isActive = true;

	}

	void NuttyCameraSystem::SetFreeCamera(bool _state)
	{
		//get the active camera component and set it to free cam mode
	}


	NuttyCameraComponent* NuttyCameraSystem::CreateCamera(const char* _name)
	{
		//creates camera, places in tracking map and returns the entities camera component
		return nullptr;
	}

	NuttyEntity* NuttyCameraSystem::GetActiveCameraEntity()
	{
		return activeCamera;
	}

	glm::mat4 NuttyCameraSystem::GetViewMatrix()
	{
		//get active cameras view matrix and return it
		return glm::mat4();
	}



}
