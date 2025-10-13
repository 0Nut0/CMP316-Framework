#include "Game.h"
#include "ID3D11Renderer.h"

Nutty::Game::Game(ID3D11Renderer* _rInterface)
{
	rInterface = _rInterface;
}


Nutty::Game::~Game() 
{
	
}

void Nutty::Game::update(float dt) 
{
	//calls the run function for the current scene of the game	
	rInterface->beginScene();

	rInterface->endScene();


}

void Nutty::Game::init() 
{

}






extern "C" __declspec(dllexport) Nutty::Game* createGame(ID3D11Renderer* renderer) 
{
	return new Nutty::Game(renderer);
}

extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}

