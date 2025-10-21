#include "DefaultCam.h"

namespace Nutty 
{
	Camera::Camera(ID3D11Device* _device, ID3D11DeviceContext* _context, IInput* _input)
	{
		device = _device;
		context = _context;
		input = _input;

		moveSpeed = 5.f;
		lookSensitivity = 2.f;
	}

	Camera::~Camera()
	{
	
	
	}
	void Camera::Init(float nearPlane,float farPlane,float fov,float aspect,float width,float height) 
	{
		https://stackoverflow.com/questions/13665932/calculating-the-viewing-frustum-in-a-3d-space
		//float height = 2 * farPlane * tanf(fov / 2);
		//float width = height * aspect;

		orthoMat = DirectX::XMMatrixPerspectiveFovLH(1.7f,16.f/9.f,0.1f,100.f);
		//orthoMat = DirectX::XMMatrixOrthographicLH(640.f,480.f,0.1f,100.f);


	

		

	}

	void Camera::HandleInput(float dt) 
	{
		if (input->IsKeyPressed(SDLK_W))
		{
			XMFLOAT3 lookDir;
			lookDir.x = DirectX::XMVectorGetByIndex(lookAt,0);
			lookDir.y = DirectX::XMVectorGetByIndex(lookAt,1);
			lookDir.z = DirectX::XMVectorGetByIndex(lookAt,2);

			//move the position along the lookat direction
			position.x = lookDir.x * (moveSpeed * dt);
			position.z = lookDir.z * (moveSpeed * dt);
		}


		bool a = input->IsKeyPressed(SDLK_A);
		bool d = input->IsKeyPressed(SDLK_D);

		if ( a||d )
		{
			XMFLOAT3 rVecDir;
			rVecDir.x = DirectX::XMVectorGetByIndex(RightVec, 0);
			rVecDir.y = DirectX::XMVectorGetByIndex(RightVec, 1);
			rVecDir.z = DirectX::XMVectorGetByIndex(RightVec, 2);

			if (a) 
			{
				position.x-= rVecDir.x * (moveSpeed * dt);
			
			}
			else if (d) 
			{
				position.x += rVecDir.x * (moveSpeed * dt);

			}
		}


	}
	void Camera::Update(float dt) 
	{
		up = { 0.f,1.f,0.f,1.f };
		lookAt = { 0.f,0.f,1.f,1.f };
		DirectX::XMFLOAT3 rotRad;


		//set position vector and caculate rotation in radians
		rotRad.x = DirectX::XMConvertToRadians(rotation.x);
		rotRad.y = DirectX::XMConvertToRadians(rotation.y);
		rotRad.z = DirectX::XMConvertToRadians(rotation.z);

		DirectX::XMVECTOR positionVector = DirectX::XMLoadFloat3(&position);
		DirectX::XMMATRIX rotationMat = DirectX::XMMatrixRotationRollPitchYaw(rotRad.x,rotRad.y,rotRad.z);
		//update look at direction and up vector by cameras rotation
		lookAt = DirectX::XMVector3TransformCoord(lookAt,rotationMat);
		up = DirectX::XMVector3TransformCoord(up, rotationMat);

		lookAt = DirectX::XMVectorAdd(positionVector ,lookAt);
		

		RightVec = DirectX::XMVector3Cross(lookAt, up);
		RightVec *= DirectX::XMVector3TransformCoord(RightVec, rotationMat);

		viewMat = DirectX::XMMatrixLookAtLH(positionVector, lookAt, up );


		

	}



	DirectX::XMFLOAT3 Nutty::Camera::GetPosition()
	{
		return position;
	}
	void Nutty::Camera::SetPosition(DirectX::XMFLOAT3 _position)
	{
		position = _position;
	}
	DirectX::XMFLOAT3 Camera::GetRotation()
	{
		return rotation;
	}
	void Camera::SetRotation(DirectX::XMFLOAT3 _rotation)
	{
		rotation = _rotation;
	}
	DirectX::XMMATRIX Camera::GetViewMat()
	{
		return viewMat;
	}
	DirectX::XMMATRIX Camera::GetOrthoMat()
	{
		return orthoMat;
	}

	void Nutty::Camera::SetLookSensitivity(float _multiplier) 
	{
		lookSensitivity = _multiplier;
	}
	void Nutty::Camera::SetMoveSpeed(float _speed) 
	{
		moveSpeed = _speed;
	}
	float Nutty::Camera::GetMoveSpeed()
	{
		return moveSpeed;
	}
	float Nutty::Camera::GetLookSensitivity() 
	{
		return lookSensitivity;
	}
}
