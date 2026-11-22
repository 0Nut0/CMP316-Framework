#pragma once

#define NOMINMAX

//#include "SharedInterfaces/IEngine.h"
#include "Windows.h"
#include <memory>
#include <functional>
#include "SDL3/SDL.h"
#include "Engine/INutyCore.h"

namespace Nutty 
{

	enum class EngineState
	{
		GAME_STATE,
		EDITOR_STATE
	};

	class INuttyApp;
	class Game;
	class NuttyRendererBGFX;
	class NuttyCameraSystem;
	class NuttyInput;
	class NuttyECS;
	class NuttyTransformer;
	class NuttySceneManager;
	class NuttyResourceManager;
	struct NuttySystem;
	struct NuttyEditorSystem;
	class NuttyTextureLoader;
	class NuttyImGui;
	class NuttyFileLoader;
	class NuttyShaderManager;
	class NuttyPhysics;
	class NuttyPlayerSystem;
	class NuttyTimeManager;
	class NuttyGameObjectManager;
	class Logger;
	struct IGame;
	struct INuttyEditor;


	//alternative to doing c style cast for a function pointer, means i can store a ref to the create or destroy
	//functions in the header instead of cpp file.
	using GameCreate = Nutty::INuttyApp* (__stdcall*)(Nutty::NuttySystem* _system);
	using GameDestroy = void (__stdcall*)(Nutty::INuttyApp* _game);

	using EditorCreate = Nutty::INuttyApp*(__stdcall*) (Nutty::NuttyEditorSystem* _system);
	using EditorDestroy = void (__stdcall*)(Nutty::INuttyApp* _editor);

	class NuttyCore : public INuttyCore
	{
	public:

		NuttyCore(SDL_Window* wHnd);
		~NuttyCore();

		void Init(float _displayWidth, float _displayHeight, float _renderNearPlane, float _renderFarPlane) override;
		void Shutdown() override;

		bool Run() override;
		void HandleWindowEvents(bool* _quit);
		void HandleEngineGUI();

		//void PrepareSwapContext(EngineState _state) override;
		void SwapContext();
		void Reset();
		void DestroyCurrentApp();
		void CreateApp();

		void AllowContextSwapping(bool _state);

	private:
		SDL_Window* window;

		//used by game, contains interface pointers to the concrete systems. passed over the dll boundary
		std::unique_ptr<NuttySystem> nutty_system;
		std::unique_ptr<NuttyEditorSystem> nutty_EditorSystem;
		//used by engine. These are the actual system instances tied to the engines heap.
		std::unique_ptr<NuttyRendererBGFX> nutty_Renderer;
		std::unique_ptr<NuttyPhysics> nutty_Physics;
		std::unique_ptr<NuttyCameraSystem> nutty_CameraSystem;
		std::unique_ptr<NuttyPlayerSystem> nutty_PlayerSystem;
		
		std::unique_ptr<NuttyInput> nutty_Input;
		std::unique_ptr<NuttyECS> nutty_ECS;
		std::unique_ptr<NuttySceneManager> nutty_SceneManager;
		std::unique_ptr<NuttyTransformer> nutty_transformer;
		std::unique_ptr<NuttyResourceManager> nutty_ResourceManager;
		std::unique_ptr<NuttyTextureLoader> nutty_TextureLoader;
		std::unique_ptr<NuttyImGui> nutty_ImGui;
		std::unique_ptr<NuttyFileLoader>nutty_FileLoader;
		std::unique_ptr<NuttyShaderManager> nutty_ShaderManager;
		std::unique_ptr<NuttyTimeManager> nutty_TimeManager;
		//std::unique_ptr<Logger> nutty_Logger;


		//std::unique_ptr<NuttyGameObjectManager> nutty_GameObjectManager;

		std::unique_ptr<NuttyGameObjectManager> nutty_gameObjectManager;

		EngineState currentState;
		EngineState newState;

		Nutty::INuttyApp* currentApp = nullptr;
		GameCreate createGameFunc;
		GameDestroy destroyGameFunc;


		EditorCreate createEditorFunc;
		EditorDestroy destroyEditorFunc;

		HMODULE gameDLL;
		HMODULE editorDLL;


		bool contextSwapAllowed;
		bool contextChanged;
	};
}






// TODO: Reference additional headers your program requires here.
