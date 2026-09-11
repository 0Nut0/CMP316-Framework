#include "LevelScene.h"
#include <iostream>
#include "Engine/NuttySystem.h"
#include "SharedInterfaces/NuttyIECS.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "Components/ResourceInfoComponent.h"
#include "GameComponents/TestComponent.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "GameObjects/Ground.h"

LevelScene::LevelScene(Nutty::NuttySystem* _system) : NuttyScene()
{
	std::cout << "I am level" << std::endl;
	nutty_System = _system;
	ecs = _system->nutty_ECS;
	collisionHandler = new GameCollisionHandler(_system->nutty_ECS, _system->nutty_IPhysics);
}

LevelScene::~LevelScene()
{
	delete collisionHandler;
}

void LevelScene::Init()
{

	Ground* ground = nutty_System->nutty_gameObjectManager->CreateGameObject<Ground>("Ground");

	


	nutty_System->nutty_ICameraSystem->CreateCameraEntity("Camera", 1.f, 0.002f, true);
}

void LevelScene::HandleInput(float _dt)
{
	nutty_System->nutty_ICameraSystem->HandleInput(_dt);
	nutty_System->nutty_playerSystem->HandleInput(_dt);
}

void LevelScene::Update(float _dt)
{
	nutty_System->nutty_Transformer->Update(_dt);
	nutty_System->nutty_ICameraSystem->Update(_dt);
	nutty_System->nutty_playerSystem->Update(_dt);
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