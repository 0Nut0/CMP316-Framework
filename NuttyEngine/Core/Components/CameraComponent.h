
#pragma once 
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"


//stores data relevant to a camera
struct NuttyCameraComponent 
{
	glm::vec3 moveDir = glm::vec3(0, 0, 0);
	glm::mat4 view = glm::lookAtLH(glm::vec3(0.f,0.f,0.f),glm::vec3(0.f,0.f,1.f),glm::vec3(0.f,1.f,0.f));

	glm::mat4 perspectiveProjectionMat;
	glm::mat4 orthoProjectionMat;
	
	//change update code to rads later to avoid small sens values
	float sensitivity = 0.001f;
	float moveSpeed = 1.f;
	float fov = 90.f;

	bool isActive;
	bool freeCamMode = true;
};