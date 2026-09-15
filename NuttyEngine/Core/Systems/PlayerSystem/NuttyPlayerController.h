#pragma once
#include "Systems/ECS/NuttyEntity.h"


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
	

	class PLAYER_CONTROLER_API NuttyPlayerController 
	{
	public:
		NuttyPlayerController() = default;
		virtual ~NuttyPlayerController() = default;

		virtual void Init(NuttyIInput* _input , INuttyPhysics* _physics, INuttyECS* _ecs);
		virtual void HandleInput();
		virtual void Update(float _dt);

		virtual void SetPlayerEntity(NuttyEntity& _entity);

		//virtual void SetPlayerState(PlayerState _state);

		


	private:
		
		NuttyIInput* input;
		INuttyPhysics* physics;
		INuttyECS* ecs;
		NuttyEntity playerEntity;


	};
}