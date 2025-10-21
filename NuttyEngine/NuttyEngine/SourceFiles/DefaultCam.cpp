#include "DefaultCam.h"

namespace Nutty 
{
	Camera::Camera(ID3D11Device* device, ID3D11DeviceContext* context)
	{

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

	void Camera::HandleInput() 
	{



	}
	void Camera::Update(float dt) 
	{
		DirectX::XMVECTOR up = { 0.f,1.f,0.f,1.f };
		DirectX::XMVECTOR lookAt = { 0.f,0.f,1.f,1.f };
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
}
