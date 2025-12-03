
#pragma once 
#include "DirectXMath.h"
struct CameraComponent 
{
	DirectX::XMFLOAT3 position = {0.f,0.f,0.f};
	DirectX::XMFLOAT3 rotation = {0.f,0.f,0.f};

	DirectX::XMMATRIX view;

	
	float oldX;
	float oldY;
	float newX;
	float newY;
	float moveSpeed = 0.5f;
	float lookSensitivity = 0.5f;

	DirectX::XMFLOAT3 lookAt = { 0.f,0.f,1.f };
	DirectX::XMFLOAT3 forward = { 0.f,0.f,1.f };
	DirectX::XMFLOAT3 up = { 0.f,1.f,0.f, };
	DirectX::XMFLOAT3 right;
};