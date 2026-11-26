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
	
}

template<typename T>
requires std::derived_from<T, Nutty::NuttyScene>
void Nutty::NuttySceneManager::SetScene(Scenes _scene)
{
	


}

void Nutty::NuttySceneManager::setSystem(NuttySystem* _system)
{
	system = _system;
}




void Nutty::NuttySceneManager::HandleInput(float _dt)
{
	system->nutty_ICameraSystem->HandleInput(_dt);
	system->nutty_playerSystem->HandleInput();

	currentScene->HandleInput(_dt);


}

void Nutty::NuttySceneManager::Update(float _dt)
{

}

void Nutty::NuttySceneManager::FixedUpdate(float _dt)
{
	system->nutty_ECS->Update(_dt);
	system->nutty_Transformer->Update(_dt);
	system->nutty_IPhysics->Update(_dt);
	system->nutty_ICameraSystem->Update(_dt);
	system->nutty_playerSystem->Update(_dt);
	system->nutty_gameObjectManager->Update(_dt);

}
void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{

	//looks at the currently selected scene and calls loop functions of the scene
	if (currentScene)
	{
		return;
	}
	double accTime = system->nutty_timeManager->GetConsumableTime();
	
	HandleInput(_dt);
	Update(_dt);

	//uses fixed time stepping logic, dt is accumulated each frame until the fixed rate is reached
	if (accTime >= fixedDeltaTime)
	{
		FixedUpdate(system->nutty_timeManager->FixedDeltaTime());
		system->nutty_timeManager->SetConsumableTime(accTime - fixedDeltaTime);
	}

	currentScene->Update(_dt);
	system->nutty_IRenderer->BeginImGui();
	currentScene->HandleGUI();
	currentScene->Render();
}




