#include "SceneManager.h"
#include "Scene.h"
//#include "ResourceManager/ResourceManager.h"
#include "Engine/NuttySystem.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "Systems/PlayerSystem/PlayerSystem.h"

Nutty::NuttySceneManager::NuttySceneManager()
{
	scene = -1;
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
	//called when hot reloading
	scenes.clear();
}
void Nutty::NuttySceneManager::SetScene(int _ind)
{
	
	//scenes[static_cast<int>(scene)]->Init();
	scene = _ind;
	scenes[scene]->Init();
	
	//maybe also call transition func here?
}

void Nutty::NuttySceneManager::setSystem(NuttySystem* _system)
{
	system = _system;
}

void Nutty::NuttySceneManager::RegisterScene(NuttyScene* _scenePtr)
{

	scenes.push_back(_scenePtr);
	//scenes.push_back(std::make_unique<NuttyScene*>());
}

void Nutty::NuttySceneManager::UnregisterScenes()
{
	for (auto& it : scenes) 
	{
		if (it)
			delete it;
	}

	scenes.clear();

}




void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{
	//looks at the currently selected scene and calls loop functions of the scene

	if (scenes.empty() || scene == -1) 
	{
		return;
	}
	system->nutty_Transformer->Update(_dt);

	scenes[scene]->HandleInput(_dt);
	system->nutty_ICameraSystem->HandleInput(_dt);
	system->nutty_playerSystem->HandleInput();

	double accTime = system->nutty_timeManager->GetConsumableTime();
	if (accTime >= fixedDeltaTime)
	{
		system->nutty_IPhysics->Update(_dt);
		system->nutty_ICameraSystem->Update(_dt);
		system->nutty_playerSystem->Update(_dt);
		//consume the time 
		system->nutty_timeManager->SetConsumableTime(accTime - fixedDeltaTime);
	}


	
	//run update cycle on engine systems

	scenes[scene]->Update(_dt);
	system->nutty_gameObjectManager->Update(_dt);
	

	system->nutty_ECS->Update(_dt);


	system->nutty_IRenderer->BeginImGui();
	scenes[scene]->HandleGUI();
	scenes[scene]->Render();
}




