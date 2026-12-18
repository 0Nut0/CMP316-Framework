#include "SceneManager.h"
#include "Scene.h"

//game must include this header 
#include "Engine/NuttySystem.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "Systems/PlayerSystem/PlayerSystem.h"

#include "Scenes/Scenes.h"

Nutty::NuttySceneManager::NuttySceneManager()
{
}

Nutty::NuttySceneManager::~NuttySceneManager()
{
}


void Nutty::NuttySceneManager::Init(/*Nutty::NuttyResourceManager* _resourceManager*/) 
{
	fixedDeltaTime = system->nutty_timeManager->FixedDeltaTime();
}

void Nutty::NuttySceneManager::Reset()
{
	registeredScenes.clear();
}

void Nutty::NuttySceneManager::SetScene(Scenes _scene)
{
	//shutdown the current scene
	//call the constructor object for that new scene
	//use the map of constructors to call scene constructor 
	if (currentScene)
	{
		currentScene->Shutdown();
		ResetSystems();
	}


		
	if (registeredScenes.contains(_scene)) 
	{
		currentScene.reset(registeredScenes[_scene]());
		//reset engine systems
		currentScene->Init();
	}
	else 
	{
		_ASSERT("SCENE NOT REGISTERED");
	}

}


void Nutty::NuttySceneManager::setSystem(NuttySystem* _system)
{
	system = _system;
}




void Nutty::NuttySceneManager::HandleInput(float _dt)
{
	system->nutty_ICameraSystem->HandleInput(_dt);

	currentScene->HandleInput(_dt);


}

void Nutty::NuttySceneManager::FixedHandleInput()
{

}

void Nutty::NuttySceneManager::Update(float _dt)
{
	system->nutty_ECS->Update(_dt);
	system->nutty_Transformer->Update(_dt);
	system->nutty_ICameraSystem->Update(_dt);
}

void Nutty::NuttySceneManager::FixedUpdate(float _dt)
{

	system->nutty_IPhysics->Update(_dt);
	system->nutty_gameObjectManager->Update(_dt);

	system->nutty_playerSystem->HandleInput();
	system->nutty_playerSystem->Update(_dt);
	currentScene->Update(_dt);


}
void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{

	//looks at the currently selected scene and calls loop functions of the scene
	if (!currentScene)
	{
		return;
	}
	

	HandleInput(_dt);

	Update(_dt);
	double accTime = system->nutty_timeManager->GetConsumableTime();
	//uses fixed time stepping logic, dt is accumulated each frame until the fixed rate is reached
	while(accTime >= fixedDeltaTime)
	{
		accTime = system->nutty_timeManager->GetConsumableTime();
		FixedUpdate(system->nutty_timeManager->FixedDeltaTime());
		//system->nutty_timeManager->SetConsumableTime(accTime - system->nutty_timeManager->FixedDeltaTime());
		system->nutty_timeManager->SetConsumableTime(0.f);
	}

	system->nutty_IRenderer->BeginImGui();
	currentScene->HandleGUI();
	currentScene->Render();
}

void Nutty::NuttySceneManager::ResetSystems()
{
	//reset ecs , physics and gameobjects
	system->nutty_ECS->Clear();
	system->nutty_gameObjectManager->Shutdown();
	system->nutty_IPhysics->Reset();
	system->nutty_timeManager->Reset();
	system->nutty_playerSystem->Shutdown();
}




