#include "SceneManager.h"
#include "Scene.h"
#include "Game.h"

Nutty::NuttySceneManager::NuttySceneManager()
{

}


void Nutty::NuttySceneManager::Reset()
{
	//called when hot reloading
	scenes.clear();
}
void Nutty::NuttySceneManager::SetScene(Scene _scene)
{
	scene = _scene;
	//maybe also call transition func here?
}

void Nutty::NuttySceneManager::setSystem(NuttySystem* _system)
{
	system = _system;
}

void Nutty::NuttySceneManager::RegisterScene(NuttyScene* _scenePtr)
{
	//scenes.emplace_back(std::make_unique<NuttyScene>(system));
}




void Nutty::NuttySceneManager::RunCurrentScene(float _dt)
{
	//looks at the currently selected scene and calls loop functions of the scene
	int index = static_cast<int>(scene);
	
	


}


