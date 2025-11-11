#pragma once


#include "NuttyICameraSystem.h"
namespace Nutty 
{
	class NuttyCameraSystem : public NuttyICameraSystem
	{
	public:
		NuttyCameraSystem();
		~NuttyCameraSystem();

		void HandleInput(float _dt) override;
		void Update(float dt) override;

		void SetCamera() override;
		CameraComponent* GetActiveCamera(Nutty::NuttyEntity _entity) override;

	private:
		Nutty::NuttyEntity currentCamera;



	};
}