#pragma once

#include "SharedInterfaces/ICollisionHandler.h"

namespace Nutty 
{
	struct INuttyPhysics;
}

class GameCollisionHandler : public Nutty::NuttyICollisionHandler 
{
public:
	GameCollisionHandler(Nutty::NuttyECS* _ecs, Nutty::INuttyPhysics* _physics);
	~GameCollisionHandler();
	void SetECS(Nutty::NuttyECS* _ecs);
	void OnCollisionEnter(Nutty::NuttyEntity* _entity1, Nutty::NuttyEntity* _entity2) override;


private:
	Nutty::NuttyECS* ecs;
	Nutty::INuttyPhysics* physics;
};
uint32_t PackBits(JPH::ObjectLayer _a, JPH::ObjectLayer _b);