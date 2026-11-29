#include "Engine/INutyCore.h"
#include "SDL3/SDL.h"
#include "Windows.h"
#define WINDOW_WIDTH 800.f
#define WINDOW_HEIGHT 600.f
#define RENDER_NEAR 0.1f
#define RENDER_FAR 20000.f

//this enables a engine side im gui button that allows runtime swapping of the active application from the game to a custom editor for your game
//this is currently disabled in the engine. DONT USE IT
#define ALLOW_SWAP_CONTEXT false

int main(int argc, char* argv[])
{
	SDL_Window* window; //pointer to window handle

	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("Engine", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);

	HMODULE coreDLL = LoadLibraryA("NuttyCore.dll");

	auto createCoreFunc = (Nutty::INuttyCore*(*)(SDL_Window*))GetProcAddress(coreDLL,"CreateCore");
	auto destroyCoreFunc = (void(*)(Nutty::INuttyCore*))GetProcAddress(coreDLL, "DestroyCore");
	
	Nutty::INuttyCore* core = createCoreFunc(window);

	core->Init(WINDOW_WIDTH, WINDOW_HEIGHT, RENDER_NEAR,RENDER_FAR);
	bool quit = core->Run();

	core->Shutdown();
	
	destroyCoreFunc(core);
	FreeLibrary(coreDLL);
	SDL_DestroyWindow(window);
	
	return 0;
}
