#include "SDL3/SDL_main.h"
#include "NuttyEngine.h"

#define WINDOW_WIDTH 800.f
#define WINDOW_HEIGHT 600.f
#define RENDER_NEAR 0.1f
#define RENDER_FAR 5000.f
#define ENABLE_EDITOR true;


int main(int argc, char* argv[])
{
	SDL_Window* window; //pointer to window handle

	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow("Engine", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);

	Nutty::EngineApp* App = new Nutty::EngineApp(window);
	App->Init(WINDOW_WIDTH, WINDOW_HEIGHT, RENDER_NEAR,RENDER_FAR);
	bool quit = App->Run();


	delete App;

	return 0;
}
