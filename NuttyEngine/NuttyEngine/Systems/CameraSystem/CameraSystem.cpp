#include "CameraSystem.h"
#include <iostream>
#include "ECS.h"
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
			if (nutty_Input->WindowFocused())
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


				activeCamera->rotation.x = newRot.x;
				activeCamera->rotation.y = newRot.y;


				activeCamera->rotation.x = SDL_clamp(activeCamera->rotation.x, DirectX::XMConvertToRadians( -80.f), DirectX::XMConvertToRadians( 80.f));
				activeCamera->rotation.y = fmod(activeCamera->rotation.y, DirectX::XMConvertToRadians( 360.f));


			}
		
			if (nutty_Input->IsKeyDown(SDL_SCANCODE_W))//scancodes used for held keys
			{
				activeCamera->position.z += (activeCamera->lookAt.z * activeCamera->moveSpeed) * _dt;
				activeCamera->position.x += (activeCamera->lookAt.x * activeCamera->moveSpeed) * _dt;
			}

			if (nutty_Input->IsKeyDown(SDL_SCANCODE_S))//keycodes used for pressed keys
			{
				activeCamera->position.z -= activeCamera->lookAt.z * activeCamera->moveSpeed * _dt;
				activeCamera->position.x -= activeCamera->lookAt.x * activeCamera->moveSpeed * _dt;
			}

			if (nutty_Input->IsKeyDown(SDL_SCANCODE_A))//keycodes used for pressed keys
			{
				activeCamera->position.x += activeCamera->right.x * activeCamera->moveSpeed * _dt;
				activeCamera->position.z += activeCamera->right.z * activeCamera->moveSpeed * _dt;
			}

			if (nutty_Input->IsKeyDown(SDL_SCANCODE_D))//keycodes used for pressed keys
			{
				activeCamera->position.x -= activeCamera->right.x* activeCamera->moveSpeed * _dt;
				activeCamera->position.z -= activeCamera->right.z* activeCamera->moveSpeed * _dt;
			}

			if (nutty_Input->IsKeyDown(SDL_SCANCODE_E))//keycodes used for pressed keys
			{
				activeCamera->position.y += activeCamera->up.y * activeCamera->moveSpeed * _dt;

			}

			if (nutty_Input->IsKeyDown(SDL_SCANCODE_Q))//keycodes used for pressed keys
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
		if (!activeCamera)
			return;

		//DirectX::XMVECTOR lookAt = DirectX::XMLoadFloat3(&activeCamera->lookAt);
		DirectX::XMVECTOR lookAt = DirectX::XMLoadFloat3(&activeCamera->lookAt);
		DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&activeCamera->position);
		DirectX::XMVECTOR up = DirectX::XMLoadFloat3(&activeCamera->up);
		DirectX::XMVECTOR right =  DirectX::XMLoadFloat3(&activeCamera->right);
		DirectX::XMFLOAT3 rotation = activeCamera->rotation;
		
		//DirectX::XMVECTOR RPY = DirectX::XMQuaternionRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);

		//DirectX::XMVECTOR pitch = DirectX::XMQuaternionRotationAxis({1,0,0}, rotation.x);
		//DirectX::XMVECTOR yaw = DirectX::XMQuaternionRotationAxis({0,1,0}, rotation.y);
		//DirectX::XMVECTOR roll = DirectX::XMQuaternionRotationAxis({0,0,1}, rotation.z);


		DirectX::XMVECTOR rotationQuat = DirectX::XMQuaternionRotationAxis({ 0,1,0,0 }, rotation.y);
		DirectX::XMVECTOR localRight = DirectX::XMVector3Rotate({ 1,0,0,0 }, rotationQuat);
		DirectX::XMVECTOR pitch = DirectX::XMQuaternionRotationAxis(localRight, rotation.x);

		rotationQuat = DirectX::XMQuaternionMultiply(rotationQuat, pitch);

		DirectX::XMVECTOR localForward = DirectX::XMVector3Rotate({ 0,0,1,0 }, rotationQuat);
		DirectX::XMVECTOR forward = DirectX::XMQuaternionRotationAxis(localForward, rotation.z);

		rotationQuat = DirectX::XMQuaternionMultiply(rotationQuat, forward);

		rotationQuat = DirectX::XMQuaternionNormalize(rotationQuat);



		//store quaternion
			//each frame apply delta quat
			//calc orient quat again












		////YPR= DirectX::XMQuaternionNormalize(YPR);
		//PY = DirectX::XMQuaternionNormalize(PY);

		/*lookAt = DirectX::XMQuaternionMultiply(lookAt, rotationQuat);
		up = DirectX::XMQuaternionMultiply(up, rotationQuat);
		right = DirectX::XMVector3Cross(lookAt, up);*/




		DirectX::XMStoreFloat3(&activeCamera->lookAt, lookAt);
		DirectX::XMStoreFloat3(&activeCamera->up, up);
		DirectX::XMStoreFloat3(&activeCamera->right, right);


		//if (activeCamera) 
		//{
		//	DirectX::XMVECTOR lookAt = DirectX::XMLoadFloat3(&activeCamera->lookAt);
		//	DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&activeCamera->position);
		//	DirectX::XMFLOAT3 rotation = activeCamera->rotation;
		//	DirectX::XMVECTOR up = DirectX::XMLoadFloat3(&activeCamera->up);

		//	DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(activeCamera->position.x, activeCamera->position.y, activeCamera->position.z);
		//	
		//	/*lookAt = DirectX::XMVector3TransformCoord(lookAt, translation);
		//	up = DirectX::XMVector3TransformCoord(up, translation);*/

		//	DirectX::XMVECTOR rotQuat = DirectX::XMQuaternionRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);

		//	DirectX::XMVECTOR rotatedLookAt = DirectX::XMVector3Rotate(lookAt, rotQuat);
		//	//DirectX::XMVECTOR rotatedUp = DirectX::XMVector3Rotate(up);
		//	

		//	DirectX::XMVECTOR right = DirectX::XMVector3Cross(rotatedLookAt, up);

		//	/*rotatedLookAt = DirectX::XMVector3Normalize(rotatedLookAt);
		//	up = DirectX::XMVector3Normalize(rotatedUp);*/
		//
		//	viewMatrix = DirectX::XMMatrixLookAtLH(position, DirectX::XMVectorAdd(position, rotatedLookAt),up);



		//	DirectX::XMStoreFloat3(&activeCamera->lookAt, rotatedLookAt);
		//	DirectX::XMStoreFloat3(&activeCamera->up, up);
		//	DirectX::XMStoreFloat3(&activeCamera->right, right);
		//
		//	std::cout << "Rotation X : " << activeCamera->rotation.x << " | " << "Rotation Y : " << activeCamera->rotation.y << " | " << "Rotation Z : " << activeCamera->rotation.z << std::endl;
		//	








		//}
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
