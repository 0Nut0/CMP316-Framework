#pragma once
#include "Singleton.h"
#include "D3D11Renderer.h"
//Engine entry point class. Responsible for initialiseing core systems that do a lot off allocation and dealocation of memory. can also contain instances of error handlers and loggers
namespace Nutty 
{
	class EngineApp 
	{
	public:

		EngineApp();


		void Init();
		void ShutDown();

		void Run(SDL_Window* wHnd);
		void HandleWindowEvents(bool* _quit);

	private:
		Nutty::Singleton<D3D11Renderer>* pRenderer;
	};
}






// TODO: Reference additional headers your program requires here.
