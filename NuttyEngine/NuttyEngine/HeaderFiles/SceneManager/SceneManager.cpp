#include "SceneManager.h"
#include "Game.h"
Nutty::NuttySceneManager::NuttySceneManager()
{
	gameScenes = nullptr;
}

void Nutty::NuttySceneManager::Init(std::map<Scene, NuttyScene*>* _scenes)
{
	gameScenes = _scenes;
}

void Nutty::NuttySceneManager::SetScene(Scene _scene)
{
	scene = _scene;
}

void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{
	//looks at the currently selected scene and calls loop functions of the scene
	NuttyScene* currentScene = gameScenes->at(scene);

	currentScene->HandleInput(_dt);
	currentScene->Update(_dt);
	currentScene->Render();
}


