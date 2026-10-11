
#include "NuttyPlayerController.h"

namespace Nutty
{
	NuttyPlayerController::NuttyPlayerController(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::NuttyITransformer* _transformSystem,Nutty::INuttyECS* _ecs, NuttyEntity* _entity)
	{
		input = _input;
		physics = _physics;
		ecs = _ecs;
		playerEntity = _entity;
		transformer = _transformSystem;
	}


	void Nutty::NuttyPlayerController::Init()
	{
	}

	void NuttyPlayerController::HandleInput()
	{
	}

	void NuttyPlayerController::Update(float _dt) 
	{

	}

	void NuttyPlayerController::SetPlayerEntity(NuttyEntity& _entity)
	{
		playerEntity = &_entity;
	}

	void NuttyPlayerController::SetCameraEntity(NuttyEntity& _entity)
	{
		cameraEntity = &_entity;
	}

	NuttyEntity* NuttyPlayerController::GetPlayerEntity() 
	{
		return playerEntity;
	};


	//void NuttyPlayerController::SetPlayerState(PlayerState _state) 
	//{
	//	state = _state;
	//}

}
