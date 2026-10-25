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
	class NuttyIInput;
	class INuttyPhysics;
	class INuttyECS;
	class NuttyTransformComponent;
	class NuttyITransformer;

	class PLAYER_CONTROLER_API NuttyPlayerController 
	{
	public:
		NuttyPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics,Nutty::NuttyITransformer* _transformSystem, Nutty::INuttyECS* _ecs, NuttyEntity& _entity);
		virtual ~NuttyPlayerController() = default;

		virtual void Init();
		virtual void HandleInput();
		virtual void Update(float _dt);

		virtual void SetPlayerEntity(NuttyEntity& _entity);
		virtual void SetCameraEntity(NuttyEntity& _enitity);
		virtual NuttyEntity GetPlayerEntity();
		//virtual void SetPlayerState(PlayerState _state);

		


	protected:
		
		NuttyIInput* input;
		INuttyPhysics* physics;
		INuttyECS* ecs;
		NuttyITransformer* transformer;
		
		NuttyEntity playerEntity;
		NuttyEntity cameraEntity;

	};
}