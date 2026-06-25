#include "LevelScene.h"
#include <iostream>
#include "Engine/NuttySystem.h"
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/MeshSytem/NuttyMaterialStage.h"
#include "SharedInterfaces/EngineState.h"
LevelScene::LevelScene(Nutty::NuttySystem* _system) : NuttyScene()
{
	std::cout << "I am level" << std::endl;
	nutty_System = _system;
	isDebug = false;
	ecs = _system->nutty_ECS;
	collisionHandler = new GameCollisionHandler(_system->nutty_ECS, _system->nutty_IPhysics);
}

LevelScene::~LevelScene()
{

}

void LevelScene::Init()
{

	pikachu = ecs->create("Pikachu");
	nutty_System->nutty_ResourceManager->LoadModel("Pikachu", "Assets/Pikachu_B.obj",false,pikachu);
	auto pPhysics = ecs->AddComponent<Nutty::NuttyPhysicsComponent>(pikachu.ent);
	t = ecs->AddComponent<Nutty::NuttyTransformComponent>(pikachu.ent);
	t->position = { 0,20,0 };
	t->scale = { 100.f,100.f,100.f };
	t->centreOrigin = true;
	auto r = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(pikachu.ent);
	r->shader = "DefaultShader";
	r->visible = true;
	r->topology = Nutty::NuttyTopology::TRI_LIST;

	pPhysics->bodyShape = JPH::EShapeSubType::Box;
	pPhysics->bodyType = JPH::EBodyType::RigidBody;
	pPhysics->motionQuality = JPH::EMotionQuality::Discrete;
	pPhysics->motionType = JPH::EMotionType::Dynamic;
	pPhysics->mass = 0.5f;

	nutty_System->nutty_IPhysics->CreateBody(pikachu , 0.1f, ObjectLayers::PLAYER);

	ground = ecs->create("Ground");
	nutty_System->nutty_ResourceManager->LoadPlane("Ground", 50, 50, ground);
	groundTransform = ecs->AddComponent<Nutty::NuttyTransformComponent>(ground.ent);

	auto groundResource = ecs->GetComponent<Nutty::NuttyResourceInfoComponent>(ground);

	nutty_System->nutty_ResourceManager->LoadSingleTexture("Ground", "DebugTexture.dds", false,Nutty::NuttyMaterialStage::ALBEDO);
	groundResource->resourceID = "Ground";
	
	auto groundRenderInfo = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(ground.ent);
	groundRenderInfo->shader = "DefaultShader";
	groundRenderInfo->visible = true;
	groundRenderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	groundTransform->position = { 0,-10,0 };
	groundTransform->scale = { 200,1.f,200 };

	auto physics = ecs->AddComponent<Nutty::NuttyPhysicsComponent>(ground.ent);
	physics->bodyShape = JPH::EShapeSubType::Box;
	physics->bodyType = JPH::EBodyType::RigidBody;
	physics->mass = 1.f;
	physics->motionQuality = JPH::EMotionQuality::Discrete;
	physics->motionType = JPH::EMotionType::Static;
	nutty_System->nutty_IPhysics->CreateBody(ground,0.1f,ObjectLayers::GROUND);



	auto camEntity = ecs->create("Camera");
	auto camComp = ecs->AddComponent<NuttyCameraComponent>(camEntity.ent);
	nutty_System->nutty_ICameraSystem->SetCamera(camEntity);


	nutty_System->nutty_IPhysics->SetCollisionHandler(collisionHandler);

}

void LevelScene::HandleInput(float _dt)
{
	nutty_System->nutty_ICameraSystem->HandleInput(_dt);
}

void LevelScene::Update(float _dt)
{
	nutty_System->nutty_Transformer->Update(_dt);
	nutty_System->nutty_ICameraSystem->Update(_dt);
	nutty_System->nutty_ImGui->NuttyGUIShowPerformanceStats(isDebug);

	//std::cout << "\r Pikachu Position : " << t->position.x << " | " << t->position.y << " | " << t->position.z << std::flush;
	

	nutty_System->nutty_IPhysics->Update(_dt);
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

	if (nutty_System->nutty_ImGui->NuttyGUICreateSliderFloat3("Position", &t->position.x, -1000, 1000)) 
	{
		nutty_System->nutty_Transformer->SetEntityPosition(t->position, pikachu);
	};
	if (nutty_System->nutty_ImGui->NuttyGUICreateSliderFloat3("Scale", &t->scale.x, -1000, 1000)) 
	{
		nutty_System->nutty_Transformer->SetEntityScale(t->scale, pikachu);
	};

	if (nutty_System->nutty_ImGui->NuttyGUICreateSliderFloat3("Rotation Angle : ", &t->rotationAngles.x, -180,180))
	{
		nutty_System->nutty_Transformer->SetEntityRotation(t->rotationAngles,pikachu);
	}
	
	if (nutty_System->nutty_ImGui->NuttyGUICreateSliderFloat3("GroundPosition : ", &groundTransform->position.x, -100, 100)) 
	{
		nutty_System->nutty_Transformer->SetEntityPosition(groundTransform->position,ground);

	};

	if (nutty_System->nutty_ImGui->NuttyGUICreateButton("Swap To Editor"))
	{
		nutty_System->nutty_Engine->PrepareSwapContext(Nutty::EngineState::EDITOR_STATE);
	}

	nutty_System->nutty_ImGui->NuttyGUIEnd();

}