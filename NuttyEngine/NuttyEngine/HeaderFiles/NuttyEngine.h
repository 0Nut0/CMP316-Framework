#pragma once
//#include "Singleton.h"
#include "D3D11Renderer.h"
#include "MeshSytem/MeshSystem.h"
#include "Game.h"
#include "CameraSystem/CameraSystem.h"
#include "SceneManager/SceneManager.h"
//#include "ECS.h"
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
		SDL_Window* window;

		//used by game
		std::unique_ptr<NuttySystem> nutty_system;

		//used by engine
		std::unique_ptr<NuttyD3D11Renderer> nutty_Renderer;
		std::unique_ptr<NuttyCameraSystem> nutty_CameraSystem;
		std::unique_ptr<NuttyInput> nutty_Input;
		std::unique_ptr<NuttyECS> nutty_ECS;
		std::unique_ptr<NuttyMesher> nutty_Mesher;
		std::unique_ptr<NuttySceneManager> nutty_SceneManager;
	};
}






// TODO: Reference additional headers your program requires here.
