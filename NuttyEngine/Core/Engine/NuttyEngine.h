#pragma once

#define NOMINMAX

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

	class IApp;
	class Game;
	class RendererBGFX;
	class NuttyCameraSystem;
	class Input;
	class NuttyECS;
	class NuttyTransformer;
	class NuttySceneManager;
	class ResourceManager;
	struct NuttySystem;
	struct EditorSystem;
	class NuttyTextureLoader;
	class GUI;
	class FileLoader;
	class ShaderManager;
	class NuttyPhysics;
	class NuttyPlayerSystem;
	class NuttyTimeManager;
	class NuttyGameObjectManager;
	struct IGame;
	struct IEditor;


	//alternative to doing c style cast for a function pointer, means i can store a ref to the create or destroy
	//functions in the header instead of cpp file.
	using GameCreate = Nutty::IApp* (__stdcall*)(Nutty::NuttySystem* _system);
	using GameDestroy = void (__stdcall*)(Nutty::IApp* _game);

	//using EditorCreate = Nutty::INuttyApp*(__stdcall*) (Nutty::NuttyEditorSystem* _system);
	//using EditorDestroy = void (__stdcall*)(Nutty::INuttyApp* _editor);

	class Core : public ICore
	{
	public:

		Core(SDL_Window* wHnd);
		~Core();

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
		std::unique_ptr<EditorSystem> nutty_EditorSystem;
		//used by engine. These are the actual system instances tied to the engines heap.
		std::unique_ptr<RendererBGFX> nutty_Renderer;
		std::unique_ptr<NuttyPhysics> nutty_Physics;
		std::unique_ptr<NuttyCameraSystem> nutty_CameraSystem;
		std::unique_ptr<NuttyPlayerSystem> nutty_PlayerSystem;
		std::unique_ptr<Input> nutty_Input;
		std::unique_ptr<NuttyECS> nutty_ECS;
		std::unique_ptr<NuttySceneManager> nutty_SceneManager;
		std::unique_ptr<NuttyTransformer> nutty_transformer;
		std::unique_ptr<ResourceManager> nutty_ResourceManager;
		std::unique_ptr<NuttyTextureLoader> nutty_TextureLoader;
		std::unique_ptr<GUI> nutty_ImGui;
		std::unique_ptr<FileLoader>nutty_FileLoader;
		std::unique_ptr<ShaderManager> nutty_ShaderManager;
		std::unique_ptr<NuttyTimeManager> nutty_TimeManager;
		std::unique_ptr<NuttyGameObjectManager> nutty_gameObjectManager;

		EngineState currentState;
		EngineState newState;


		//app instance members. Keeping reference to destroy or create library functions to call them later
		Nutty::IApp* currentApp = nullptr;
		GameCreate createGameFunc;
		GameDestroy destroyGameFunc;
		//EditorCreate createEditorFunc;
		//EditorDestroy destroyEditorFunc;
		//The dll modules for both editor and game
		HMODULE gameDLL;
		HMODULE editorDLL;


		bool contextSwapAllowed;
		bool contextChanged;
	};
}






// TODO: Reference additional headers your program requires here.
