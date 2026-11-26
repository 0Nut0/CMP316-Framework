#pragma once
//#include "DirectXMath.h"
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"
#include "Systems/ECS/NuttyEntity.h"
namespace Nutty 
{
	struct TransformComponent 
	{
		//global transform
		glm::vec3 position = glm::vec3{0.f,0.f,0.f};
		glm::vec3 rotationAngles = glm::vec3{0.f,0.f,0.f};
		glm::vec3 scale = glm::vec3{0.f,0.f,0.f};
		
		glm::quat orientation = glm::identity<glm::quat>();
		glm::mat4 world = glm::mat4{ 0 };
		glm::vec3 origin = glm::vec3{0.f,0.f,0.f};

		glm::vec3 forward = {0,0,-1};
		glm::vec3 up = {0,1,0};
		glm::vec3 right;

		
		//localTransform
		glm::vec3 localPosition = glm::vec3{ 0.f,0.f,0.f };
		glm::vec3 localRotationAngles = glm::vec3{ 0.f,0.f,0.f };
		glm::vec3 localScale = glm::vec3{ 1.f,1.f,1.f };
		glm::quat localOrientation = glm::identity<glm::quat>();


		//used for a camera
		glm::mat4 view;
		glm::mat4 viewNoPosition;

		NuttyEntity parent;

		bool isCamera = false;
		bool centreOrigin = false;
		bool isValid = true;
	
		bool hasUpdated = false;
	};
}
