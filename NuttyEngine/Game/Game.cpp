#include "Game.h"
#include "Engine/NuttySystem.h"
namespace Nutty 
{
	Nutty::Game::Game(Nutty::NuttySystem* _nutty_System)
	{
		system = _nutty_System;
		//level = new LevelScene(_nutty_System);
		//level = new 
		level = new LevelScene(_nutty_System);

	}

	Nutty::Game::~Game() 
	{
		//scenes are deleted by the scene manager
	}


	void Nutty::Game::Init(entt::meta_ctx* _meta) 
	{
		//register scenes with the scene manager 
		system->nutty_SceneManager->RegisterScene(level);
		system->nutty_SceneManager->SetScene(static_cast<int>(Scene::Level));

		//replace this dlls meta context with the custom one as entt generates a default one over dll boundary
		entt::locator<entt::meta_ctx>::reset(_meta);
		//register entt::meta types here

	}

	void Nutty::Game::Shutdown() 
	{
		//dont delete scenes here as the scene manager already does this 
	}

	//create game on the DLL's heap


}

extern "C" __declspec(dllexport) Nutty::Game* createGame(Nutty::NuttySystem* _nutty_System)
{
	return new Nutty::Game(_nutty_System);
}
//delete the Game in the DLL's heap
extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}
