
#pragma once
#include "CameraComponent.h"
#include "ECS.h"

namespace Nutty 
{
	class NuttyICameraSystem 
	{

		virtual void HandleInput(float _dt);
		virtual void Update(float dt);

		virtual void SetCamera();
		virtual CameraComponent* GetActiveCamera(Nutty::NuttyEntity _entity);
	};
}