#include "LevelScene.h"
#include <iostream>
#include "SharedInterfaces/NuttyIECS.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "Components/ResourceInfoComponent.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "GameObjects/Ground.h"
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

	


	nutty_System->nutty_ICameraSystem->CreateCameraEntity("Camera", 1.f, 0.002f, true);
}

void LevelScene::HandleInput(float _dt)
{
	nutty_System->nutty_ICameraSystem->HandleInput(_dt);
	//nutty_System->nutty_playerSystem->HandleInput();
}

void LevelScene::Update(float _dt)
{
	nutty_System->nutty_Transformer->Update(_dt);
	nutty_System->nutty_ICameraSystem->Update(_dt);
	//nutty_System->nutty_playerSystem->Update(_dt);
	//std::cout << "\r Pikachu Position : " << t->position.x << " | " << t->position.y << " | " << t->position.z << std::flush;
	

	nutty_System->nutty_IPhysics->Update(_dt);
}

void LevelScene::Render()
{
	nutty_System->nutty_IRenderer->Render();
}
void LevelScene::HandleGUI() 
{



}