#pragma once

#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "External/entt/entt.hpp"
#include "glm/glm.hpp"
#include "Systems/ECS/NuttyEntity.h"



namespace Nutty 
{
	class NuttyInput;
	class NuttyECS;
	//system class for managing multiple cameras based on a single active one
	class NuttyCameraSystem : public NuttyICameraSystem
	{
	public:
		NuttyCameraSystem(NuttyECS* _ecs, NuttyInput* _input);
		~NuttyCameraSystem();

		void HandleInput(float _dt) override;
		void Update(float dt) override;
		void Init() override;
		void SetCamera(NuttyEntity& _ent) override;
		void SetFreeCamera(bool _state) override;
		void SetFOV(float _fov, NuttyEntity& _camera) override;

		NuttyEntity CreateCameraEntity(std::string _name, float moveSpeed, float sensitivity, bool _makeActive, bool _freeCamMode) override;

		NuttyEntity* GetActiveCameraEntity() override;


		glm::mat4 GetViewMatrix();
		glm::mat4 GetViewMatrixNoPosition();
		glm::vec3 GetCamPosition();
		glm::vec3 GetCamRotation();
	private:

		NuttyECS* nutty_ECS;
		NuttyInput* nutty_Input;
		
		
		NuttyEntity activeCamera;
		std::map<const char*, NuttyEntity> cameras;

		bool CamRotationToggled;



		
	};
}