#include "CameraSystem.h"
#include <iostream>
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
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
		activeCamera = nutty_ECS->Registry()->try_get<CameraComponent>(currentCamera);
		//handle camera mouse input on the currently active Camera
		if (activeCamera) 
		{
			if (nutty_Input->WindowFocused() && nutty_Input->IsKeyPressed(SDL_SCANCODE_E))
			{
			/*	activeCamera->oldX = activeCamera->newX;
				activeCamera->oldY = activeCamera->newY;*/
				//get the current mouse pos
				activeCamera->newX = nutty_Input->GetRelativeMousePositionX();
				activeCamera->newY = nutty_Input->GetRelativeMousePositionY();

				nutty_Input->LockMouseToCentre();
				//send mouse to centre window to get centre pos


				//DirectX::XMFLOAT3 newRot = { activeCamera->newY * activeCamera->lookSensitivity,activeCamera->newX * activeCamera->lookSensitivity,0.f };
				
				DirectX::XMFLOAT3 newRot = { DirectX::XMConvertToRadians((activeCamera->newY * activeCamera->lookSensitivity) * _dt),DirectX::XMConvertToRadians((activeCamera->newX * activeCamera->lookSensitivity) * _dt),0.f };


				activeCamera->angles.x = newRot.x;
				activeCamera->angles.y = newRot.y;

				activeCamera->angles.x = SDL_clamp(activeCamera->angles.x, DirectX::XMConvertToRadians( -80.f), DirectX::XMConvertToRadians( 80.f));
				activeCamera->angles.y = fmod(activeCamera->angles.y, DirectX::XMConvertToRadians( 360.f));


			}
			
			DirectX::XMVECTOR direction = { 0,0,0,1 };

			if (nutty_Input->IsKeyDown(SDL_Scancode::SDL_SCANCODE_W)) 
			{
				DirectX::XMVECTOR newPos = DirectX::XMVectorScale(activeCamera->forward, (activeCamera->moveSpeed * _dt));

				activeCamera->position = DirectX::XMVectorAdd(activeCamera->position, newPos);
			
			}
			if (nutty_Input->IsKeyDown(SDL_Scancode::SDL_SCANCODE_D)) 
			{
				DirectX::XMVECTOR newPos = DirectX::XMVectorScale(activeCamera->right, (activeCamera->moveSpeed * _dt));

				activeCamera->position = DirectX::XMVectorAdd(activeCamera->position, newPos);
			}
			if(nutty_Input->IsKeyDown(SDL_Scancode::SDL_SCANCODE_A))
			{
				DirectX::XMVECTOR newPos = DirectX::XMVectorScale(activeCamera->right, (activeCamera->moveSpeed * _dt));

				activeCamera->position = DirectX::XMVectorSubtract(activeCamera->position, newPos);
			}
			if (nutty_Input->IsKeyDown(SDL_Scancode::SDL_SCANCODE_S))
			{
				DirectX::XMVECTOR newPos = DirectX::XMVectorScale(activeCamera->forward, (activeCamera->moveSpeed * _dt));

				activeCamera->position = DirectX::XMVectorSubtract(activeCamera->position, newPos);
			}

			

			

			//std::cout << "Direction : " << DirectX::XMVectorGetX(direction) << "  : x " << DirectX::XMVectorGetY(direction) << " : y " << DirectX::XMVectorGetZ(direction) << " : z " << std::endl;

		}


	}

	void NuttyCameraSystem::Update(float dt)
	{
		if (!activeCamera)
			return;
		//construct yaw and pitch based on rotation deltas
		/*DirectX::XMVECTOR yaw = DirectX::XMQuaternionRotationAxis({ 0,1,0,1 }, activeCamera->angles.y);
		DirectX::XMVECTOR pitch = DirectX::XMQuaternionRotationAxis({1,0,0,1}, activeCamera->angles.x);
		*/

		DirectX::XMVECTOR yaw = DirectX::XMQuaternionRotationAxis({ 0,1,0,1 }, activeCamera->angles.y);
		DirectX::XMVECTOR right = DirectX::XMVector3Rotate({ 1,0,0,1 }, yaw);
		DirectX::XMVECTOR pitch = DirectX::XMQuaternionRotationAxis(right, activeCamera->angles.x);


		//describe a complete orientation delta of the camera
		DirectX::XMVECTOR delta = DirectX::XMQuaternionMultiply(yaw,pitch);

		delta = DirectX::XMQuaternionNormalize(delta);

		//apply the delta to existing orientation to then create a new orientation
		DirectX::XMVECTOR newOrientation = DirectX::XMQuaternionMultiply(activeCamera->orientation, delta);

		newOrientation = DirectX::XMQuaternionNormalize(newOrientation);

		activeCamera->orientation = newOrientation;

		//define global axes and rotate these to create cameras local axes
		DirectX::XMVECTOR gX = {1,0,0,1};
		DirectX::XMVECTOR gY = {0,1,0,1};
		DirectX::XMVECTOR gZ = {0,0,1,1};


		//if no rotation then we are aligned with the globa axes so just use them instead
		if (!DirectX::XMVector4Equal(activeCamera->orientation, { 0,0,0,1 })) 
		{
			activeCamera->forward = DirectX::XMVector3Rotate(gZ, activeCamera->orientation);
			activeCamera->right = DirectX::XMVector3Rotate(gX, activeCamera->orientation);
			activeCamera->up = DirectX::XMVector3Rotate(gY, activeCamera->orientation);

			activeCamera->forward = DirectX::XMVector3Normalize(activeCamera->forward);
			activeCamera->right = DirectX::XMVector3Normalize(activeCamera->right);
			activeCamera->up = DirectX::XMVector3Normalize(activeCamera->up);

		}
		//position taken from camera , this would have been changed by input		

		//look at created using the local forward direction of the camera plus the position 
		DirectX::XMVECTOR lookAt = DirectX::XMVectorAdd(activeCamera->position, activeCamera->forward);


		//calculate view matrix 
		//lookAt = DirectX::XMVectorSetW(lookAt, 1);
		//if the rotation of the camera is zero then we are looking straight along the z axis so we will set a defualt to calculate the view safely
	
		viewMatrix = DirectX::XMMatrixLookAtLH(activeCamera->position, lookAt, gY);
		
		std::cout << "Orientation : " << " x : " << DirectX::XMVectorGetX(activeCamera->orientation) << " | " << " y : " << DirectX::XMVectorGetY(activeCamera->orientation) << " | " << " z : " << DirectX::XMVectorGetZ(activeCamera->orientation) << std::endl;

	}


	void NuttyCameraSystem::SetCamera(NuttyEntity*  _entity)
	{
		currentCamera = _entity->ent;
	}

	CameraComponent* NuttyCameraSystem::GetActiveCamera(NuttyEntity _entity)
	{
		CameraComponent* camera = nutty_ECS->Registry()->try_get<CameraComponent>(_entity.ent);
		if (!camera) 
		{
			std::cout << "Entity with Name : " << _entity._name << " Has no Camera Component" << std::endl;
		}
		return camera;
		
	}

	DirectX::XMMATRIX NuttyCameraSystem::GetViewMatrix()
	{
		return viewMatrix;
	}

}
