
#pragma once 
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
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
	glm::vec3 position = glm::vec3(0,0,0);
	glm::vec2 rotation = glm::vec3(0,0,0);
	
	glm::vec3 forward = glm::vec3(0,0,1);
	glm::vec3 up = glm::vec3(0, 1, 0);
	glm::vec3 right;
	
	glm::vec3 moveDir = glm::vec3(0, 0, 0);

	glm::mat4 view = glm::lookAtLH(glm::vec3(0.f,0.f,0.f),glm::vec3(0.f,0.f,-1.f),glm::vec3(0.f,1.f,0.f));

	
	//change update code to rads later to avoid small sens values
	float sensitivity = 0.001f;
	float moveSpeed = 1.f;

	bool isActive;
	bool freeCamMode;
};