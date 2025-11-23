#pragma once

#include "DirectXMath.h"
#include "NuttyICameraSystem.h"
#include "Input.h"

namespace Nutty 
{
	//system class for managing multiple cameras based on a single active one
	class NuttyCameraSystem : public NuttyICameraSystem
	{
	public:
		NuttyCameraSystem(NuttyECS* _ecs, NuttyInput* _input);
		~NuttyCameraSystem();

		void HandleInput(float _dt) override;
		void Update(float dt) override;
		void Init() override;
		void SetCamera(const NuttyEntity& _ent) override;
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