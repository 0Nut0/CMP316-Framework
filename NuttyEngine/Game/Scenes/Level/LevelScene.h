
#pragma once

#include "Systems/SceneManager/Scene.h"
#include "External/entt/entt.hpp"



class LevelScene : public Nutty::NuttyScene
{
public:
	
	LevelScene(Nutty::NuttySystem* _system);
	~LevelScene();
	virtual void Init() override;
	virtual void HandleInput(float _dt) override;
	virtual void Update(float dt) override;
	virtual void Render() override;
	virtual void HandleGUI() override;

private:
	Nutty::NuttyECS* ecs;
	bool isDebug;
};