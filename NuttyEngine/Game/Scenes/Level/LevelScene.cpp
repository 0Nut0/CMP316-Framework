#include "LevelScene.h"
#include <iostream>
#include "Engine/NuttySystem.h"
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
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
	auto pPhysics = ecs->AddComponent<Nutty::NuttyPhysicsComponent>(pikachu.ent);
	t = ecs->AddComponent<Nutty::NuttyTransformComponent>(pikachu.ent);
	t->position = { 0,1000,0 };
	t->scale = { 100.f,100.f,100.f };
	auto r = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(pikachu.ent);
	r->shader = "DefaultShader";
	r->visible = true;
	
	pPhysics->bodyShape = JPH::EShapeSubType::Box;
	pPhysics->bodyType = JPH::EBodyType::RigidBody;
	pPhysics->motionQuality = JPH::EMotionQuality::Discrete;
	pPhysics->motionType = JPH::EMotionType::Dynamic;
	pPhysics->mass = 0.5f;

	nutty_System->nutty_IPhysics->CreateBody(pikachu, glm::vec3{ 1.f,1.f,1.f }, 0.5f, ObjectLayers::MOVING);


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

	std::cout << "\r Pikachu Position : " << t->position.x << " | " << t->position.y << " | " << t->position.z << std::flush;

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

	nutty_System->nutty_ImGui->NuttyGUICreateSliderFloat3("Position", &t->position.x, -1000, 1000);


	nutty_System->nutty_ImGui->NuttyGUIEnd();

}