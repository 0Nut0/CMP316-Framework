#include "SDL3/SDL.h"

#include <iostream>
#include "NuttyEngine.h"
#include <functional>

Nutty::EngineApp::EngineApp(SDL_Window* wHnd) : window(wHnd)
{
	input = new n_Input(wHnd);
	rInterface = new D3D11Renderer(wHnd);
	GameObjInterface = new GameObjectManager(50);


	GraphicsContext* cont = rInterface->GetGraphicsContext();

	int x;
	int y;

	SDL_GetWindowSize(window, &x, &y);

	camera = new Camera(cont->device, cont->deviceContext,input,x,y);
	cube = new Cube(cont->device,cont->deviceContext);
}

void Nutty::EngineApp::Init()
{
	//pRenderer = Singleton<D3D11Renderer>::GetInstance(window);

}

void Nutty::EngineApp::ShutDown()
{


}

void Nutty::EngineApp::Run()
{
	double deltaTime = 0.f;
	Uint64 currentTime = 0.f;
	Uint64 prevTime = 0.f;
	bool quit = false;

	HMODULE gameDLL = LoadLibraryA("Game.dll");

	//create a Nutty::Game pointer Function pointer with param of renderer interface and cast to the address of the extern function in the dll
	auto createGameFunc = (Nutty::Game * (*)(ID3D11Renderer*,ICamera*,ICube*,IInput*,IGameObject*))GetProcAddress(gameDLL, "createGame");
	
	auto destroyGameFunc = (void(*)(Nutty::Game*))GetProcAddress(gameDLL, "destroyGame");


	Nutty::Game* game = createGameFunc(rInterface,camera,cube,input,GameObjInterface);



	game->init();

	while (!quit)
	{
		prevTime = currentTime;
		currentTime = SDL_GetPerformanceCounter();
		deltaTime = (double)((currentTime - prevTime) * 1000 / (double)SDL_GetPerformanceFrequency());
		//currentTime = SDL_GetTicksNS();
		/*deltaTime = (double)currentTime - (double)prevTime;
		prevTime = currentTime;*/

		HandleWindowEvents(&quit);
		game->HandleInput(deltaTime);
		game->update(deltaTime);

	}




	if (!window)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "COULDNT CREATE WINDOW %s\n", SDL_GetError());
	}

	destroyGameFunc(game);
	FreeLibrary(gameDLL);


	//runs the sdl main loop

}

void Nutty::EngineApp::HandleWindowEvents(bool* _quit)
{
	SDL_Event event;
	int w;
	int h;
	bool handled = false;
	//used initialy then event for resizing will takeover on a window resize
	SDL_GetWindowSize(window, &w, &h);
	input->GetWindowDimensions(w, h);

	while (SDL_PollEvent(&event))
	{
		//window dimensions
		switch (event.type)
		{
		case::SDL_EVENT_QUIT:
			*_quit = true;
			break;

		case::SDL_EVENT_WINDOW_RESIZED:
		{
			int w = event.window.data1;
			int h = event.window.data2;
			input->GetWindowDimensions(w, h);
			SDL_SetWindowSize(window, w, h);
			rInterface->SetWindowDimensions(w, h);
		}	//tell renderer new dimensions of the window and other dependant classes
			break;

		case::SDL_EVENT_KEY_DOWN:
			
			//find the keycode of the key pressed, pass to input
			SDL_Keycode code;

			code = event.key.scancode;
			input->setKey(code);

			break;
		
		case::SDL_EVENT_WINDOW_FOCUS_GAINED:

			//call functions that rely on window focus
			input->SetWindowFocused(true);
			SDL_SetWindowRelativeMouseMode(window, true);

			break;

		case::SDL_EVENT_WINDOW_FOCUS_LOST:
			input->SetWindowFocused(false);
			SDL_SetWindowRelativeMouseMode(window, false);

			break;
		case::SDL_EVENT_MOUSE_MOTION:

			//if (!handled) 
			{
				float xPos = event.motion.xrel;
				float yPos = event.motion.yrel;
				SDL_Log("X,Y: %f%f", event.motion.x, event.motion.y);
				input->SetRelativeMousePositions(xPos,yPos);
				handled = true;
			
			}
			break;

		}
	}
}
