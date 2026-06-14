#include "LevelScene.h"
#include <iostream>
#include "Engine/NuttySystem.h"
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
LevelScene::LevelScene(Nutty::NuttySystem* _system) : NuttyScene(_system)
{
	std::cout << "I am level" << std::endl;
	isDebug = false;
	ecs = _system->nutty_ECS;
}

LevelScene::~LevelScene()
{

}

void LevelScene::Init()
{
	////init the level here
	//auto Obj1 = ecs->create("Object 1");
	//ecs->AddComponent<Nutty::TransformComponent>(Obj1.ent);
	//auto* t = ecs->GetComponent<Nutty::TransformComponent>(Obj1.ent);
	//t->scale = DirectX::XMFLOAT3(20, 20, 20);	
	//ecs->AddComponent<Nutty::MeshComponent>(Obj1.ent);
	//auto* mesh = ecs->GetComponent<Nutty::MeshComponent>(Obj1.ent);
	//mesh->type = Nutty::CUBE;


	//auto Camera = ecs->create("Camera");
	//ecs->AddComponent<CameraComponent>(Camera);
	//ecs->AddComponent<Nutty::TransformComponent>(Camera);
	//auto camComp = ecs->GetComponent<CameraComponent>(Camera.ent);
	//camComp->lookSensitivity = 2.f;
	//camComp->moveSpeed = 1.f;
	//
	//sets the active camera
	//nutty_System->nutty_ICameraSystem->SetCamera(&Camera);
	//creates all meshes
	//nutty_System->nutty_IMesher->CreateMesh(ecs->Registry());
	auto pikachu = ecs->create("Pikachu");
	nutty_System->nutty_ResourceManager->LoadModel("Pikachu", "Assets/Pikachu_B.obj",false,pikachu);

	auto r = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(pikachu.ent);
	r->shader = "DefaultShader";
	r->visible = true;
}

void LevelScene::HandleInput(float _dt)
{
	nutty_System->nutty_ICameraSystem->HandleInput(_dt);
//	nutty_System->nutty_Transformer->Update(_dt);
}

void LevelScene::Update(float _dt)
{
	nutty_System->nutty_ICameraSystem->Update(_dt);
	//nutty_System->nutty_Transformer->Update(_dt);
	nutty_System->nutty_ImGui->NuttyGUIShowPerformanceStats(isDebug);

}

void LevelScene::Render()
{
	nutty_System->nutty_IRenderer->Render(ecs->Registry());
}
void LevelScene::HandleGUI() 
{
	nutty_System->nutty_IRenderer->BeginImGui();

	nutty_System->nutty_ImGui->NuttyGUIBegin("IM GAME: ");

	nutty_System->nutty_ImGui->NuttyGUICreateCheckbox("Enable Debug", &isDebug);

	nutty_System->nutty_ImGui->NuttyGUIEnd();

}