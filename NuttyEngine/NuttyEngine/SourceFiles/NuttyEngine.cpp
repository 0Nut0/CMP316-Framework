#include "SDL3/SDL.h"

#include "SDL3/SDL_main.h"
#include <iostream>

//Window event function. this will pass on the triggered event onto the input class
void HandleWindowEvents(bool* _quit)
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




void update(float _dt)
{
	//std::cout << "DeltaTime in tick : " << SDL_GetTicks() << "| " << _dt <<" ms" << std::endl;
}


int main(int argc, char* argv[])
{
	SDL_Window* window; //pointer to window handle
	bool quit = false;
	double deltaTime = 0.f;
	Uint64 currentTime = 0.f;
	Uint64 prevTime = 0.f;
	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow("Engine", 1920, 1080, 0);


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



	if (!window)
	{

		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "COULDNT CREATE WINDOW %s\n", SDL_GetError());

		return -1;
	}

}


