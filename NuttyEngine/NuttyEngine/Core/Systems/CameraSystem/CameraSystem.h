#pragma once

#include "DirectXMath.h"
#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "Input/Input.h"
#include "External/entt/entt.hpp"

namespace Nutty 
{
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
		void SetCamera(NuttyEntity* _ent) override;
		CameraComponent* GetActiveCamera(NuttyEntity _entity) override;

		DirectX::XMMATRIX GetViewMatrix();

	private:
		entt::entity currentCamera;

		DirectX::XMMATRIX viewMatrix;
		NuttyECS* nutty_ECS;
		NuttyInput* nutty_Input;
		
		CameraComponent* activeCamera;
	};
}