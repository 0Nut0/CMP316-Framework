
#pragma once 
#include "glm/glm.hpp"
//struct CameraComponent 
//{
//	DirectX::XMVECTOR position = {0.f,0.f,0.f};
//	DirectX::XMFLOAT3 angles = {0.f,0.f,0.f};
//	DirectX::XMVECTOR orientation = { 0.f,0.f,0.f,1.f };
//
//
//	DirectX::XMMATRIX view;
//
//	
//	float oldX;
//	float oldY;
//	float newX;
//	float newY;
//	float moveSpeed = 0.5f;
//	float lookSensitivity = 0.5f;
//
//
//
//	DirectX::XMVECTOR forward = { 0.f,0.f,1.f,0.f };
//	DirectX::XMVECTOR up = { 0.f,1.f,0.f,0.f };
//	DirectX::XMVECTOR right = { 1.f,0.f,0.f,1.f };
//
//};

struct NuttyCameraComponent 
{
	glm::vec3 position;
	glm::vec3 rotation;
	glm::mat4 view;
	
	bool isActive;
};