#pragma once
#include <iostream>

#include "NuttyRendererD3D11/D3D11Renderer.h"
#include "TransformSystem/TransformSystem.h"
#include "MeshSytem/MeshSystem.h"
#include "SceneManager/SceneManager.h"


#include "imgui.h"
#include "bgfx/bgfx.h"
namespace Nutty 
{
	class Game;
	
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

		//used by engine. These are the actual system instances tied to the engines heap.
		std::unique_ptr<NuttyD3D11Renderer> nutty_Renderer;
		std::unique_ptr<NuttyCameraSystem> nutty_CameraSystem;
		std::unique_ptr<NuttyInput> nutty_Input;
		std::unique_ptr<NuttyECS> nutty_ECS;
		std::unique_ptr<NuttyMesher> nutty_Mesher;
		std::unique_ptr<NuttySceneManager> nutty_SceneManager;
		std::unique_ptr<NuttyTransformer> nutty_transformer;
	};
}






// TODO: Reference additional headers your program requires here.
