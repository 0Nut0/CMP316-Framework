#pragma once

#include "SharedInterfaces/ICollisionHandler.h"
namespace Nutty 
{
	struct INuttyPhysics;
}

class GameCollisionHandler : public Nutty::NuttyICollisionHandler 
{
public:
	GameCollisionHandler(Nutty::INuttyECS* _ecs, Nutty::INuttyPhysics* _physics);
	~GameCollisionHandler();
	void SetECS(Nutty::INuttyECS* _ecs);
	void OnCollisionEnter(Nutty::NuttyEntity* _entity1, Nutty::NuttyEntity* _entity2) override;


private:
	Nutty::INuttyECS* ecs;
	Nutty::INuttyPhysics* physics;
};
