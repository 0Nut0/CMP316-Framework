#include "SDL3/SDL_main.h"
#include "NuttyEngine.h"




int main(int argc, char* argv[])
{
	SDL_Window* window; //pointer to window handle
	//SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_WARP_MOTION, "1");
	//SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_MODE_CENTER, "1");

	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow("Engine", 1920, 1080, SDL_WINDOW_RESIZABLE);
	//SDL_SetWindowRelativeMouseMode(window, true);



	Nutty::EngineApp* App = new Nutty::EngineApp(window);
	App->Init();
	App->Run();

	return 0;
}
