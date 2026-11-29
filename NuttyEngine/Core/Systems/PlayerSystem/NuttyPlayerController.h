#pragma once
#include "Systems/ECS/NuttyEntity.h"
#include "glm/glm.hpp"
#include "PrivateInterfaces/IInput.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include "SharedInterfaces/NuttyIECS.h"
#include <iostream>




#ifdef COMPILING
	#define PLAYER_CONTROLER_API __declspec(dllexport)
#else
	#define PLAYER_CONTROLER_API __declspec(dllimport)
#endif
//ties with input system to not just handle player input but also manage the physical movement of the player alongside physics

namespace Nutty 
{
	class IInput;
	class IPhysics;
	class IECS;
	class TransformComponent;
	class ITransformer;

	class PLAYER_CONTROLER_API NuttyPlayerController 
	{
	public:
		NuttyPlayerController(Nutty::IInput* _input, Nutty::IPhysics* _physics,Nutty::ITransformer* _transformSystem, Nutty::IECS* _ecs, NuttyEntity& _entity);
		virtual ~NuttyPlayerController() = default;

		virtual void Init();
		virtual void HandleInput();
		virtual void Update(float _dt);

		virtual void SetPlayerEntity(NuttyEntity& _entity);
		virtual void SetCameraEntity(NuttyEntity& _enitity);
		virtual NuttyEntity GetPlayerEntity();
		//virtual void SetPlayerState(PlayerState _state);

		


	protected:
		
		IInput* input;
		IPhysics* physics;
		IECS* ecs;
		ITransformer* transformer;
		
		NuttyEntity playerEntity;
		NuttyEntity cameraEntity;

	};
}