
#pragma once
#include "Components/CameraComponent.h"
#include <string>

namespace Nutty 
{
	struct NuttyEntity;
	//interface class used by the game
	class NuttyICameraSystem 
	{
	public:
		virtual void HandleInput(float _dt)=0;
		virtual void Update(float dt)=0;
		virtual void Init() = 0;
		virtual void SetCamera(NuttyEntity& _ent)=0;
		virtual NuttyEntity CreateCameraEntity(std::string _name, float moveSpeed, float sensitivity, bool _makeActive,bool _freeCamMode) = 0;
		virtual void SetFreeCamera(bool _state) = 0;
		virtual void SetFOV(float _fov, NuttyEntity& _camera) = 0;
		virtual NuttyEntity* GetActiveCameraEntity() = 0;
	};
}