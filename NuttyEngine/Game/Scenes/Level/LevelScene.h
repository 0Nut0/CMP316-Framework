
#pragma once

#include "SceneManager/Scene.h"
#include "entt/entt.hpp"

class LevelScene : public Nutty::NuttyScene
{
public:
	
	LevelScene(Nutty::NuttySystem* _system);

	virtual void Init() override;
	virtual void HandleInput(float _dt) override;
	virtual void Update(float dt) override;
	virtual void Render() override;

private:
	Nutty::NuttyECS* ecs;
};