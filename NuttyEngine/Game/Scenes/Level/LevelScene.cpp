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

#include "Input/KeyCodes.h"
#include "Systems/SceneManager/SceneManager.h"
#include "Scenes/Scenes.h"

void LevelScene::Init()
{
	std::cout << "I am level" << std::endl;
	ecs = system->nutty_ECS;

	Ground* ground = system->nutty_gameObjectManager->CreateGameObject<Ground>("Ground");
	
	Nutty::NuttyEntity groundEntity = ground->GetEntity();
	system->nutty_Transformer->SetEntityScale({ 100,1,100 }, groundEntity);
	
	player = system->nutty_gameObjectManager->CreateGameObject<Player>("Player");
	
	theBox = system->nutty_gameObjectManager->CreateGameObject<Box>("theBox");

	Nutty::NuttyEntity boxEntity = theBox->GetEntity();

	system->nutty_Transformer->SetEntityPosition({ 0,100,0 }, boxEntity);

	theOtherBox = system->nutty_gameObjectManager->CreateGameObject<Box>("theOtherBox");
	

	Nutty::NuttyEntity otherboxEntity = theOtherBox->GetEntity();

	system->nutty_Transformer->SetEntityPosition({ 0,200,0 }, otherboxEntity);

	sphere = system->nutty_gameObjectManager->CreateGameObject<Sphere>("Sphere");

	Sky* sky = system->nutty_gameObjectManager->CreateGameObject<Sky>("Sky");
	

}

void LevelScene::Shutdown()
{
	//cleanup things here
}

void LevelScene::HandleInput(float _dt)
{
	//quick scene test
	if (system->nutty_IInput->IsKeyPressed(Nutty_KeyCode::NUTTY_KEYCODE_P)) 
	{
		system->nutty_SceneManager->SetScene(Nutty::Scenes::LEVEL);
	}
}

void LevelScene::Update(float _dt)
{

}

void LevelScene::Render()
{
	system->nutty_IRenderer->Render();
}
void LevelScene::HandleGUI() 
{
	system->nutty_ImGui->NuttyGUIBegin("Player Stats");
	std::string label;

	label = "Player Vel:" + std::to_string(player->GetVelocity().x) + " | " + std::to_string(player->GetVelocity().y) + " | " + std::to_string(player->GetVelocity().z);

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());

	Nutty::TransformComponent* p = system->nutty_ECS->GetComponent<Nutty::TransformComponent>(player->GetEntity());

	label = "Player Pos:" + std::to_string(p->position.x) + " | " + std::to_string(p->position.y) + " | " + std::to_string(p->position.z);

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());


	Nutty::NuttyEntity* camera = system->nutty_ICameraSystem->GetActiveCameraEntity();
	
	auto camT = system->nutty_ECS->GetComponent<Nutty::TransformComponent>(*camera);

	label = "Camera Rotation: " + std::to_string(camT->rotationAngles.x) + " :x | " + std::to_string(camT->rotationAngles.y) + " :y | " + std::to_string(camT->rotationAngles.z) + " :z";

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Forward Vector: " + std::to_string(camT->forward.x) + " :x | " + std::to_string(camT->forward.y) + " :y | " + std::to_string(camT->forward.z) + " :z";

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Right Vector: " + std::to_string(camT->right.x) + " :x | " + std::to_string(camT->right.y) + " :y | " + std::to_string(camT->right.z) + " :z";

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());

	label = "Camera Up Vector: " + std::to_string(camT->up.x) + " :x | " + std::to_string(camT->up.y) + " :y | " + std::to_string(camT->up.z) + " :z";

	system->nutty_ImGui->NuttyGUICreateText(label.c_str());

	system->nutty_ImGui->NuttyGUIEnd();


	system->nutty_ImGui->NuttyGUIBegin("DEBUG:");

	std::string dtString = "DeltaTime" + std::to_string(system->nutty_timeManager->ElapsedTime());
	system->nutty_ImGui->NuttyGUICreateText(dtString.c_str());


	Nutty::NuttyEntity boxEntity = theBox->GetEntity();
	glm::vec3 boxPosition = ecs->GetComponent<Nutty::TransformComponent>(boxEntity)->position;
	label = "Box Pos:" + std::to_string(boxPosition.x) + " | " + std::to_string(boxPosition.y) + " | " + std::to_string(boxPosition.z);
	system->nutty_ImGui->NuttyGUICreateText(label.c_str());


	system->nutty_ImGui->NuttyGUIEnd();

	


}