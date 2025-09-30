#include "SDL3/SDL_main.h"
#include "NuttyEngine.h"

int main(int argc, char* argv[])
{
	SDL_Window* window; //pointer to window handle

	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow("Engine", 1920, 1080, 0);

	Nutty::EngineApp* App = new Nutty::EngineApp(window);
	App->Init();
	App->Run();

	return 0;
}
