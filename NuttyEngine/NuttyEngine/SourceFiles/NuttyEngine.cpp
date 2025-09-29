#include "SDL3/SDL.h"

#include <iostream>
#include "NuttyEngine.h"



Nutty::EngineApp::EngineApp()
{
	Init();
}

void Nutty::EngineApp::Init()
{
	pRenderer = Singleton<D3D11Renderer>::GetInstance();
	
	pRenderer->getRealInstance()->func();

}

void Nutty::EngineApp::ShutDown()
{


}

void Nutty::EngineApp::Run(SDL_Window* wHnd)
{
	double deltaTime = 0.f;
	Uint64 currentTime = 0.f;
	Uint64 prevTime = 0.f;
	bool quit = false;
	while (!quit)
	{
		prevTime = currentTime;
		currentTime = SDL_GetTicksNS();
		//HandleWindowEvents(&quit);

		deltaTime = (double)currentTime - (double)prevTime;
		prevTime = currentTime;




		//MAY USE THIS INSTEAD LATER AS ITS SLIGHTLY MORE PRECISE
		//currentTime = SDL_GetPerformanceCounter();
		//deltaTime = (double)((currentTime - prevTime) * 1000 / (double)SDL_GetPerformanceFrequency());
	}


	if (!wHnd)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "COULDNT CREATE WINDOW %s\n", SDL_GetError());
	}



	//runs the sdl main loop

}

void Nutty::EngineApp::HandleWindowEvents(bool* _quit)
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case::SDL_EVENT_QUIT:
			*_quit = true;
			break;

		}
	}
}
