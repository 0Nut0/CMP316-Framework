#include "DefaultCam.h"
#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL.h"
namespace Nutty 
{
	Camera::Camera(ID3D11Device* _device, ID3D11DeviceContext* _context, IInput* _input,int width,int height)
	{
		device = _device;
		context = _context;
		input = _input;

		moveSpeed = 0.1f;
		lookSensitivity = 2.f;
		forward = { 0.f,0.f,1.f,1.f };
		lookAt = { 0.f,0.f,1.f,1.f };
		up = { 0.f,1.f,0.f,1.f };
		RightVec = { 1.f,0.f,0.f,1.f };
	}

	Camera::~Camera()
	{
	
	
	}
	void Camera::Init(float nearPlane,float farPlane,float fov,float aspect) 
	{
		
		https://stackoverflow.com/questions/13665932/calculating-the-viewing-frustum-in-a-3d-space
		//float height = 2 * farPlane * tanf(fov / 2);
		//float width = height * aspect;

		orthoMat = DirectX::XMMatrixPerspectiveFovLH(1.7f,16.f/9.f,0.1f,1000.f);
		//orthoMat = DirectX::XMMatrixOrthographicLH(640.f,480.f,0.1f,100.f);


	

		

	}

	void Camera::HandleInput(float dt)
	{
		//if focus is on the engine window then we can lock the cursor to the centre of the screent to calculate cam rotations
		if (input->WindowFocused())
		{
			int rX = input->GetRelativeMousePositionX();
			int rY = input->GetRelativeMousePositionY();

			

			rotation.y += rX * lookSensitivity;
			rotation.x -= rY * lookSensitivity;
		}



		if (input->IsKeyDown(SDL_SCANCODE_W))//scancodes used for held keys
		{
			position.z += moveSpeed * dt;
		}

		if (input->IsKeyDown(SDL_SCANCODE_S))//keycodes used for pressed keys
		{
			position.z -= moveSpeed * dt;
		}

		if (input->IsKeyDown(SDL_SCANCODE_A))//keycodes used for pressed keys
		{
			position.x -= moveSpeed * dt;
		}

		if (input->IsKeyDown(SDL_SCANCODE_D))//keycodes used for pressed keys
		{
			position.x += moveSpeed * dt;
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
