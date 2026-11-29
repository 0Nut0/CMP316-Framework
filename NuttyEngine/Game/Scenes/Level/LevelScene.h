
#pragma once

#include "Systems/SceneManager/Scene.h"
#include "External/entt/entt.hpp"
#include "Systems/ECS/NuttyEntity.h"
#include "Engine/NuttySystem.h"

class Sphere;
class Player;
class Box;
class Sky;
class LevelScene : public Nutty::NuttyScene
{
public:
	
	using NuttyScene::NuttyScene;
	virtual void Init() override;
	virtual void Shutdown() override;
	virtual void HandleInput(float _dt) override;
	virtual void Update(float dt) override;
	virtual void Render() override;
	virtual void HandleGUI() override;

private:
	std::vector<Nutty::NuttyEntity*> world;

	Nutty::INuttyECS* ecs;
	
	Box* theBox;
	Player* player;
	Box* theOtherBox;
	Sphere* sphere;
	Sky* sky;

};