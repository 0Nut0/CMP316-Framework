#pragma once
//#include "Singleton.h"
#include "D3D11Renderer.h"
#include "Input.h"
#include "Game.h"
#include "DefaultCam.h"
#include "GameObjectManager.h"
//Engine entry point class. Responsible for initialiseing core systems that do a lot off allocation and dealocation of memory. can also contain instances of error handlers and loggers
namespace Nutty 
{
	class EngineApp 
	{
	public:

		EngineApp(SDL_Window* wHnd);


		void Init();
		void ShutDown();

		void Run();
		void HandleWindowEvents(bool* _quit);

	private:
		//Nutty::D3D11Renderer* pRenderer;
		
		SDL_Window* window;
		ID3D11Renderer* rInterface;
		ICamera* camera;
		IInput* input;
		ICube* cube;
		IGameObject* GameObjInterface;
		
	};
}






// TODO: Reference additional headers your program requires here.
