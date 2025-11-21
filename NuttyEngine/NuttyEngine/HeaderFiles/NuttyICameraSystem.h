
#pragma once
#include "CameraComponent.h"
#include "ECS.h"

namespace Nutty 
{
	//interface class used by the game
	class NuttyICameraSystem 
	{
	public:
		virtual void HandleInput(float _dt)=0;
		virtual void Update(float dt)=0;
		virtual void Init() = 0;
		virtual void SetCamera(const NuttyEntity& _ent)=0;
		virtual CameraComponent* GetActiveCamera(NuttyEntity _entity) = 0;
	};
}