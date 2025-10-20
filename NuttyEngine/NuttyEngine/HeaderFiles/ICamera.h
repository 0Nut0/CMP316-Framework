#pragma once
#include "DirectXMath.h"
#include "d3d11.h"
//interface class for the camera
class ICamera 
{
public:
	virtual DirectX::XMFLOAT3 GetPosition() = 0;
	virtual DirectX::XMFLOAT3 GetRotation() = 0;
	virtual DirectX::XMMATRIX GetViewMat() = 0;
	virtual DirectX::XMMATRIX GetOrthoMat() = 0;

	virtual void SetPosition(DirectX::XMFLOAT3 _position) = 0;
	virtual void SetRotation(DirectX::XMFLOAT3 _rotation) = 0;

	virtual void Init(float nearPlane, float farPlane, float fov, float aspect, float width , float height) = 0;

	virtual void HandleInput() = 0;
	virtual void Update(float dt) = 0;


};