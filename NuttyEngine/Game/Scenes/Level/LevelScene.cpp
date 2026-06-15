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
	
	auto pikachu = ecs->create("Pikachu");
	nutty_System->nutty_ResourceManager->LoadModel("Pikachu", "Assets/Pikachu_B.obj",false,pikachu);

	auto r = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(pikachu.ent);
	r->shader = "DefaultShader";
	r->visible = true;

	auto camEntity = ecs->create("Camera");
	auto camComp = ecs->AddComponent<NuttyCameraComponent>(camEntity.ent);
	
	nutty_System->nutty_ICameraSystem->SetCamera(camEntity);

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