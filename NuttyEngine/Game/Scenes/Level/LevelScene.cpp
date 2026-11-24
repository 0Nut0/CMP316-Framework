#include "LevelScene.h"
#include <iostream>
#include "SharedInterfaces/NuttyIECS.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "Components/ResourceInfoComponent.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "GameObjects/Ground.h"
#include "GameObjects/Player/Player.h"
#include "GameObjects/Box/Box.h"
#include "GameObjects/Wall/Wall.h"

#include "GameObjects/Sphere/Sphere.h"
#include "GameObjects/Sky/Sky.h"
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
	
	Nutty::NuttyEntity groundEntity = ground->GetEntity();
	nutty_System->nutty_Transformer->SetEntityScale({ 100,1,100 }, groundEntity);
	
	player = nutty_System->nutty_gameObjectManager->CreateGameObject<Player>("Player");
	
	theBox = nutty_System->nutty_gameObjectManager->CreateGameObject<Box>("theBox");

	Nutty::NuttyEntity boxEntity = theBox->GetEntity();

	nutty_System->nutty_Transformer->SetEntityPosition({ 0,100,0 }, boxEntity);

	theOtherBox = nutty_System->nutty_gameObjectManager->CreateGameObject<Box>("theOtherBox");
	

	Nutty::NuttyEntity otherboxEntity = theOtherBox->GetEntity();

	nutty_System->nutty_Transformer->SetEntityPosition({ 0,200,0 }, otherboxEntity);

	sphere = nutty_System->nutty_gameObjectManager->CreateGameObject<Sphere>("Sphere");

	Sky* sky = nutty_System->nutty_gameObjectManager->CreateGameObject<Sky>("Sky");
	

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
	std::string label;

	label = "Player Vel:" + std::to_string(player->GetVelocity().x) + " | " + std::to_string(player->GetVelocity().y) + " | " + std::to_string(player->GetVelocity().z);

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());

	Nutty::NuttyTransformComponent* p = nutty_System->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(player->GetEntity());

	label = "Player Pos:" + std::to_string(p->position.x) + " | " + std::to_string(p->position.y) + " | " + std::to_string(p->position.z);

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());


	Nutty::NuttyEntity* camera = nutty_System->nutty_ICameraSystem->GetActiveCameraEntity();
	
	auto camT = nutty_System->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(*camera);

	label = "Camera Rotation: " + std::to_string(camT->rotationAngles.x) + " :x | " + std::to_string(camT->rotationAngles.y) + " :y | " + std::to_string(camT->rotationAngles.z) + " :z";

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Forward Vector: " + std::to_string(camT->forward.x) + " :x | " + std::to_string(camT->forward.y) + " :y | " + std::to_string(camT->forward.z) + " :z";

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Right Vector: " + std::to_string(camT->right.x) + " :x | " + std::to_string(camT->right.y) + " :y | " + std::to_string(camT->right.z) + " :z";

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Up Vector: " + std::to_string(camT->up.x) + " :x | " + std::to_string(camT->up.y) + " :y | " + std::to_string(camT->up.z) + " :z";

	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());

	nutty_System->nutty_ImGui->NuttyGUIEnd();


	nutty_System->nutty_ImGui->NuttyGUIBegin("DEBUG:");

	std::string dtString = "DeltaTime" + std::to_string(nutty_System->nutty_timeManager->ElapsedTime());
	nutty_System->nutty_ImGui->NuttyGUICreateText(dtString.c_str());


	Nutty::NuttyEntity boxEntity = theBox->GetEntity();
	glm::vec3 boxPosition = ecs->GetComponent<Nutty::NuttyTransformComponent>(boxEntity)->position;
	label = "Box Pos:" + std::to_string(boxPosition.x) + " | " + std::to_string(boxPosition.y) + " | " + std::to_string(boxPosition.z);
	nutty_System->nutty_ImGui->NuttyGUICreateText(label.c_str());


	nutty_System->nutty_ImGui->NuttyGUIEnd();

	


}