#pragma once

#define NOMINMAX


#include <iostream>
#include "SDL3/SDL.h"
#include "SharedInterfaces/IEngine.h"
namespace Nutty 
{

	class Game;
	class NuttyRendererBGFX;
	class NuttyCameraSystem;
	class NuttyInput;
	class NuttyECS;
	class NuttyTransformer;
	class NuttyMesher;
	class NuttySceneManager;
	class NuttyResourceManager;
	struct NuttySystem;
	struct NuttyEditorSystem;
	class NuttyTextureLoader;
	class NuttyImGui;
	class NuttyFileLoader;
	class NuttyShaderManager;
	class NuttyPhysics;



	class EngineApp : public NuttyIEngine
	{
	public:

		EngineApp(SDL_Window* wHnd);
		~EngineApp();

		void Init(float _displayWidth, float _displayHeight);
		void ShutDown();

		bool Run();
		void HandleWindowEvents(bool* _quit);

		void PrepareSwapContext(EngineState _state) override;
		void Reset();

		void RegisterComponentTypes();


	private:
		void PerformContextSwap();
		SDL_Window* window;

		//used by game, contains interface pointers to the concrete systems. passed over the dll boundary
		std::unique_ptr<NuttySystem> nutty_system;
		std::unique_ptr<NuttyEditorSystem> nutty_EditorSystem;
		//used by engine. These are the actual system instances tied to the engines heap.
		std::unique_ptr<NuttyRendererBGFX> nutty_Renderer;
		std::unique_ptr<NuttyPhysics> nutty_Physics;
		std::unique_ptr<NuttyCameraSystem> nutty_CameraSystem;
		std::unique_ptr<NuttyInput> nutty_Input;
		std::unique_ptr<NuttyECS> nutty_ECS;
		std::unique_ptr<NuttyMesher> nutty_Mesher;
		std::unique_ptr<NuttySceneManager> nutty_SceneManager;
		std::unique_ptr<NuttyTransformer> nutty_transformer;
		std::unique_ptr<NuttyResourceManager> nutty_ResourceManager;
		std::unique_ptr<NuttyTextureLoader> nutty_TextureLoader;
		std::unique_ptr<NuttyImGui> nutty_ImGui;
		std::unique_ptr<NuttyFileLoader>nutty_FileLoader;
		std::unique_ptr<NuttyShaderManager> nutty_ShaderManager;

		EngineState state;
		bool openEditor;
		bool contextChanged;
	};
}






// TODO: Reference additional headers your program requires here.
