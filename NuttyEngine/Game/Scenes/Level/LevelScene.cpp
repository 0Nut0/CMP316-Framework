#include "LevelScene.h"
#include <iostream>
#include "SharedInterfaces/NuttyIECS.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "Components/ResourceInfoComponent.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "GameObjects/Ground.h"
#include "GameObjects/Player/Player.h"

#include <string>

LevelScene::LevelScene(Nutty::NuttySystem* _system) : NuttyScene()
{
	std::cout << "I am level" << std::endl;
	nutty_System = _system;
	ecs = _system->nutty_ECS;
}

LevelScene::~LevelScene()
{
}

void LevelScene::Init()
{

	Ground* ground = nutty_System->nutty_gameObjectManager->CreateGameObject<Ground>("Ground");

	player = nutty_System->nutty_gameObjectManager->CreateGameObject<Player>("Player");
	


	//nutty_System->nutty_ICameraSystem->CreateCameraEntity("Camera", 100.f, 0.5f, true);
}

void LevelScene::HandleInput(float _dt)
{

}

void LevelScene::Update(float _dt)
{

}

void LevelScene::Render()
{
	nutty_System->nutty_IRenderer->Render();
}
void LevelScene::HandleGUI() 
{
	nutty_System->nutty_ImGui->NuttyGUIBegin("Player Stats");
	std::string playerVelocity;

	playerVelocity = "Player Vel:" + std::to_string(player->GetVelocity().x) + " | " + std::to_string(player->GetVelocity().y) + " | " + std::to_string(player->GetVelocity().z);

	nutty_System->nutty_ImGui->NuttyGUICreateText(playerVelocity.c_str());

	
	nutty_System->nutty_ImGui->NuttyGUICreateText(playerVelocity.c_str());

	nutty_System->nutty_ImGui->NuttyGUIEnd();


}