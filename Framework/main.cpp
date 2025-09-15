#include "SDL3/SDL.h"

#include "SDL3/SDL_main.h"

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

float CalculateDeltaTime(float& _dt) 
{
	


}


void update() 
{
	
}

int main(int argc, char* argv[]) 
{
	SDL_Window* window; //pointer to window handle
	bool quit = false;
	float deltaTime = 0.f;
	
	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow("Engine", 1920, 1080, 0);


	while (!quit)
	{
		CalculateDeltaTime(deltaTime);
		HandleWindowEvents(&quit);
		update();
	}



	if (!window) 
	{

		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "COULDNT CREATE WINDOW %s\n", SDL_GetError());

		return -1;
	}

}


