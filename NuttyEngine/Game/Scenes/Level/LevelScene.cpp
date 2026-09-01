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
#include "GameObjects/TestGA.h"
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

	//create game entities, leave camera and sky outside of world
	Nutty::NuttyEntity* ground = ecs->Create("Ground", true);
	Nutty::NuttyTransformComponent* groundT = ecs->AddComponent<Nutty::NuttyTransformComponent>(*ground);
	nutty_System->nutty_ResourceManager->LoadSingleTexture("Plane", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);
	groundT->scale = { 500,500,500 };
	groundT->position = { 0,0,0 };
	groundT->centreOrigin = true;

	Nutty::NuttyRenderInfoComponent* groundR = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(*ground);
	groundR->topology = Nutty::NuttyTopology::TRI_STRIP;
	nutty_System->nutty_ResourceManager->LoadPlane("Plane", 50, 50, *ground);


	//player 

	Nutty::NuttyEntity* player = nutty_System->nutty_playerSystem->CreatePlayerEntity("Player", 100, 1.f, { 0,100,0 }, {0,0,0},{10,20,10});


	//add custom test component to player entity
	auto testComp = ecs->AddComponent<TestComponent>(player->ent);


	//create camera and skybox
	auto camEntity = nutty_System->nutty_ICameraSystem->CreateCameraEntity("Camera", 1.f, 0.005f, true);
	auto sky = ecs->Create("Sky", true);
	nutty_System->nutty_ResourceManager->LoadSingleTexture("Sky", "Sky.dds", false, Nutty::NuttyMaterialStage::ALBEDO);
	nutty_System->nutty_ResourceManager->LoadSphere("Sky", *sky,true);
	nutty_System->nutty_IPhysics->SetCollisionHandler(collisionHandler);

	//nutty_System->nutty_Transformer->MakeEntityParentOf(player,camEntity);


	//Nutty::NuttyGameObject* obj = nutty_System->nutty_gameObjectManager->CreateObject<Nutty::NuttyGameObject>("Cube", true);
	//nutty_System->nutty_ResourceManager->LoadCube("Cube",obj->GetEntity(), false);
	TestGA* obj = ecs->CreateGameObject<TestGA>("Test");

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