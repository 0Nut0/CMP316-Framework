
#pragma once 
#include "DirectXMath.h"
struct CameraComponent 
{
	DirectX::XMFLOAT3 position;
	DirectX::XMFLOAT3 rotation;

	DirectX::XMMATRIX view;

	float lookSensitivity;
	

	DirectX::XMFLOAT3 forward;
	DirectX::XMFLOAT3 up;
	DirectX::XMFLOAT3 right;
};