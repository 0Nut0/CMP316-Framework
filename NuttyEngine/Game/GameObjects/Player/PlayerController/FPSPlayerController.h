#pragma once

#include "systems/PlayerSystem/NuttyPlayerController.h"

class FPSPlayerController : public Nutty::NuttyPlayerController
{
public:
	FPSPlayerController();
	~FPSPlayerController();

	 void Init(Nutty::NuttyIInput* _input, Nutty::INuttyPhysics* _physics, Nutty::INuttyECS* _ecs) override;
	 void HandleInput() override;
	 void Update(float _dt) override;



private:
};