#include "CameraSystem.h"
#include <iostream>
namespace Nutty 
{
	NuttyCameraSystem::NuttyCameraSystem(NuttyECS* _ecs,IInput* _input)
	{
		ecs = _ecs;
		input = _input;
	}

	NuttyCameraSystem::~NuttyCameraSystem()
	{

	}

	void NuttyCameraSystem::Init()
	{

	}
	void NuttyCameraSystem::HandleInput(float _dt)
	{
		activeCamera = ecs->Registry()->try_get<CameraComponent>(currentCamera);
		//handle camera mouse input on the currently active Camera
		if (activeCamera) 
		{
			if (input->WindowFocused())
			{
			/*	activeCamera->oldX = activeCamera->newX;
				activeCamera->oldY = activeCamera->newY;*/
				//get the current mouse pos
				activeCamera->newX = input->GetRelativeMousePositionX();
				activeCamera->newY = input->GetRelativeMousePositionY();

				input->LockMouseToCentre();
				//send mouse to centre window to get centre pos


				//DirectX::XMFLOAT3 newRot = { activeCamera->newY * activeCamera->lookSensitivity,activeCamera->newX * activeCamera->lookSensitivity,0.f };
				
				DirectX::XMFLOAT3 newRot = { DirectX::XMConvertToRadians((activeCamera->newY * activeCamera->lookSensitivity) * _dt),DirectX::XMConvertToRadians((activeCamera->newX * activeCamera->lookSensitivity) * _dt),0.f };


				activeCamera->rotation.x = newRot.x;
				activeCamera->rotation.y = newRot.y;


				activeCamera->rotation.x = SDL_clamp(activeCamera->rotation.x, DirectX::XMConvertToRadians( -80.f), DirectX::XMConvertToRadians( 80.f));
				activeCamera->rotation.y = fmod(activeCamera->rotation.y, DirectX::XMConvertToRadians( 360.f));


			}
		
			if (input->IsKeyDown(SDL_SCANCODE_W))//scancodes used for held keys
			{
				activeCamera->position.z += (activeCamera->lookAt.z * activeCamera->moveSpeed) * _dt;
				activeCamera->position.x += (activeCamera->lookAt.x * activeCamera->moveSpeed) * _dt;
			}

			if (input->IsKeyDown(SDL_SCANCODE_S))//keycodes used for pressed keys
			{
				activeCamera->position.z -= activeCamera->lookAt.z * activeCamera->moveSpeed * _dt;
				activeCamera->position.x -= activeCamera->lookAt.x * activeCamera->moveSpeed * _dt;
			}

			if (input->IsKeyDown(SDL_SCANCODE_A))//keycodes used for pressed keys
			{
				activeCamera->position.x += activeCamera->right.x * activeCamera->moveSpeed * _dt;
				activeCamera->position.z += activeCamera->right.z * activeCamera->moveSpeed * _dt;
			}

			if (input->IsKeyDown(SDL_SCANCODE_D))//keycodes used for pressed keys
			{
				activeCamera->position.x -= activeCamera->right.x* activeCamera->moveSpeed * _dt;
				activeCamera->position.z -= activeCamera->right.z* activeCamera->moveSpeed * _dt;
			}

			if (input->IsKeyDown(SDL_SCANCODE_E))//keycodes used for pressed keys
			{
				activeCamera->position.y += activeCamera->up.y * activeCamera->moveSpeed * _dt;

			}

			if (input->IsKeyDown(SDL_SCANCODE_Q))//keycodes used for pressed keys
			{
				activeCamera->position.y -= activeCamera->up.y * activeCamera->moveSpeed * _dt;

			}
		}
		else 
		{
			std::cout << "THERE IS NO SET ACTIVE CAMERA. PLEASE SET AN ACTIVE CAMERA" << std::endl;
		}


	}

	void NuttyCameraSystem::Update(float dt)
	{

		if (activeCamera) 
		{
			DirectX::XMVECTOR lookAt = DirectX::XMLoadFloat3(&activeCamera->lookAt);
			DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&activeCamera->position);
			DirectX::XMFLOAT3 rotation = activeCamera->rotation;
			DirectX::XMVECTOR up = DirectX::XMLoadFloat3(&activeCamera->up);


			DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(activeCamera->position.x, activeCamera->position.y, activeCamera->position.z);



			DirectX::XMVECTOR rotQuat = DirectX::XMQuaternionRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);



			DirectX::XMVECTOR rotatedLookAt = DirectX::XMVector3Rotate(lookAt, rotQuat);
			DirectX::XMVECTOR rotatedUp = DirectX::XMVector3Rotate(up, rotQuat);

			DirectX::XMVECTOR right = DirectX::XMVector3Cross(rotatedLookAt, rotatedUp);

			/*rotatedLookAt = DirectX::XMVector3Normalize(rotatedLookAt);
			up = DirectX::XMVector3Normalize(rotatedUp);*/
		
			viewMatrix = DirectX::XMMatrixLookAtLH(position, DirectX::XMVectorAdd(position, rotatedLookAt), rotatedUp);



			DirectX::XMStoreFloat3(&activeCamera->lookAt, rotatedLookAt);
			DirectX::XMStoreFloat3(&activeCamera->up, up);
			DirectX::XMStoreFloat3(&activeCamera->right, right);
		
			std::cout << "Rotation X : " << activeCamera->rotation.x << " | " << "Rotation Y : " << activeCamera->rotation.y << " | " << "Rotation Z : " << activeCamera->rotation.z << std::endl;

			//set the position of the look at to our cameras position
		
		
		}


		//update camera rotations on the current camera
		//activeCamera->up = { 0.f,1.f,0.f,1.f };
		//activeCamera->lookAt = { 0.f,0.f,1.f,1.f };
		//DirectX::XMFLOAT3 rotRad;


		////set position vector and caculate rotation in radians
		//rotRad.x = DirectX::XMConvertToRadians(activeCamera->rotation.x);
		//rotRad.y = DirectX::XMConvertToRadians(activeCamera->rotation.y);
		//rotRad.z = DirectX::XMConvertToRadians(activeCamera->rotation.z);

		//DirectX::XMVECTOR positionVector = DirectX::XMLoadFloat3(&activeCamera->position);
		//DirectX::XMMATRIX rotationMat = DirectX::XMMatrixRotationRollPitchYaw(rotRad.x, rotRad.y, rotRad.z);
		////update look at direction and up vector by cameras rotation
		//activeCamera->lookAt = DirectX::XMVector3TransformCoord(activeCamera->lookAt, rotationMat);
		//activeCamera->up = DirectX::XMVector3TransformCoord(activeCamera->up, rotationMat);

		//activeCamera->lookAt = DirectX::XMVectorAdd(positionVector, activeCamera->lookAt);


		//activeCamera->right = DirectX::XMVector3TransformCoord(activeCamera->right, rotationMat);

		//viewMatrix = DirectX::XMMatrixLookAtLH(positionVector, activeCamera->lookAt, activeCamera->up);
	}


	void NuttyCameraSystem::SetCamera(const NuttyEntity&  _entity)
	{
		currentCamera = _entity.ent;
	}

	CameraComponent* NuttyCameraSystem::GetActiveCamera(NuttyEntity _entity)
	{
		CameraComponent* camera = ecs->Registry()->try_get<CameraComponent>(_entity.ent);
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
