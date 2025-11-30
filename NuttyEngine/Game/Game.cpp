#include "Game.h"

Nutty::Game::Game(Nutty::NuttySystem* _nutty_System)
{
	nutty_System = _nutty_System;

	//level = new LevelScene(_nutty_System);
}


Nutty::Game::~Game() 
{
	//delete level;

}

void Nutty::Game::Init() 
{
	//register scenes with the scene manager 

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

