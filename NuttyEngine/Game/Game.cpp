#include "Game.h"
#include "Engine/NuttySystem.h"
#include "Scenes/Level/LevelScene.h"
#include "Systems/SceneManager/SceneManager.h"

#include "Scenes/Scenes.h"

namespace Nutty 
{
	Nutty::Game::Game(Nutty::NuttySystem* _nutty_System)
	{
		system = _nutty_System;
		//level = new LevelScene(_nutty_System);
		//level = new 
		//level = new LevelScene(_nutty_System);

	}

	Nutty::Game::~Game() 
	{
		//scenes are deleted by the scene manager

		//clear the ecs
	}


	void Nutty::Game::Init(entt::meta_ctx* _meta) 
	{
		//register scenes
		system->nutty_SceneManager->RegisterScene<LevelScene>(Scenes::LEVEL);

		system->nutty_SceneManager->SetScene(Scenes::LEVEL);

	}

	void Nutty::Game::Shutdown() 
	{
		//dont delete scenes here as the scene manager already does this 

	}



}

//create game on the DLL's heap
extern "C" __declspec(dllexport) Nutty::Game* createGame(Nutty::NuttySystem* _nutty_System)
{
	return new Nutty::Game(_nutty_System);
}
//delete the Game in the DLL's heap
extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}
