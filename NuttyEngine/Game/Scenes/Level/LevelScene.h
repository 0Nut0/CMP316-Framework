
#pragma once

#include "Systems/SceneManager/Scene.h"
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
#include "CollisionHandler/GameCollisionHandler.h"
namespace Nutty 
{
	struct NuttyTransformComponent;
}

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
	Nutty::INuttyECS* ecs;
	Nutty::NuttyTransformComponent* t;
	Nutty::NuttyTransformComponent* tball;
	bool isDebug;
	Nutty::NuttyEntity* pikachu;
	Nutty::NuttyEntity* childEntity;
	Nutty::NuttyEntity* ground;
	Nutty::NuttyEntity* tank;
	Nutty::NuttyTransformComponent* groundTransform;

	GameCollisionHandler* collisionHandler;
	Nutty::NuttySystem* nutty_System;

};