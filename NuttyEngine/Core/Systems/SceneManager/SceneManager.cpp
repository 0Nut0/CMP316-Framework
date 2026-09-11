#include "SceneManager.h"
#include "Scene.h"
//#include "ResourceManager/ResourceManager.h"
#include "Engine/NuttySystem.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
Nutty::NuttySceneManager::NuttySceneManager()
{
	scene = -1;
}

Nutty::NuttySceneManager::~NuttySceneManager()
{
}


void Nutty::NuttySceneManager::Init(/*Nutty::NuttyResourceManager* _resourceManager*/) 
{
	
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

	scenes[scene]->HandleInput(_dt);
	
	scenes[scene]->Update(_dt);
	
	system->nutty_gameObjectManager->Update(_dt);

	scenes[scene]->HandleGUI();

	scenes[scene]->Render();
}




