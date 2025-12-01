#include "LevelScene.h"
#include <iostream>
#include "NuttySystem.h"
#include "ECS.h"
LevelScene::LevelScene(Nutty::NuttySystem* _system) : NuttyScene(_system)
{
	std::cout << "I am level" << std::endl;
	
	ecs = _system->nutty_ECS;
}

void LevelScene::Init()
{
	//init the level here	
}

void LevelScene::HandleInput(float _dt)
{

}

void LevelScene::Update(float dt)
{

}

void LevelScene::Render()
{

}
