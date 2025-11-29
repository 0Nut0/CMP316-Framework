#include "SceneManager.h"
Nutty::NuttySceneManager::NuttySceneManager()
{

}


void Nutty::NuttySceneManager::Reset()
{
	//called when hot reloading
	gameScenes.clear();
}
void Nutty::NuttySceneManager::SetScene(Scene _scene)
{
	scene = _scene;
}

//void Nutty::NuttySceneManager::AddSceneObject(NuttyScene* _nutty_Scene,Scene _scene)
//{
//	std::cout << "Adding Scene : " << _nutty_Scene->GetName();
//	gameScenes[_scene] = _nutty_Scene;
//}
void Nutty::NuttySceneManager::AddSceneObject(NuttyScene* _nutty_Scene, Scene _scene)
{
	std::cout << "Adding Scene : " << _nutty_Scene->GetName();
	gameScenes[_scene] = _nutty_Scene;
}


void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{
	//looks at the currently selected scene and calls loop functions of the scene
	NuttyScene* currentScene = gameScenes[scene];

	currentScene->HandleInput(_dt);
	currentScene->Update(_dt);
	currentScene->Render();
}


