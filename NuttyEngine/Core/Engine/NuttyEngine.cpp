#include "Input/Input.h"
#include "NuttyEngine.h"
#include "Systems/ECS/NuttyECS.h"

#include "Engine/NuttySystem.h"
#include "SharedInterfaces/IEditor.h"
#include "SharedInterfaces/IGame.h"
#include "SharedInterfaces/INuttyApp.h"
#include "SharedInterfaces/NuttyEditorSystem.h"

#include "Systems/CameraSystem/CameraSystem.h"
#include "Systems/GameObjectManager/GameObjectManager.h"
#include "Systems/PhysicsSystem/PhysicsSystem.h"
#include "Systems/PlayerSystem/PlayerSystem.h" 
#include "Systems/SceneManager/SceneManager.h"
#include "Systems/TimeManager/TimeManager.h"
#include "Systems/TransformSystem/TransformSystem.h"

#include "GUI/NuttyImGui.h"
#include "imgui_impl_sdl3.h"

#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
#include "ResourceManager/NuttyFileLoader.h"
#include "ResourceManager/ResourceManager.h"
#include "Systems/Logger/Logger.h"

#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BoundsShader/BoundingBoxShader.h"
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/GUIShader/NuttyGuiShader.h"
#include "Graphics/ShaderManager/ShaderManager.h"

#include <Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h>

Nutty::NuttyCore::NuttyCore(SDL_Window* wHnd) : window(wHnd)
{
	nutty_ECS = std::make_unique<NuttyECS>(); 
	nutty_gameObjectManager = std::make_unique<NuttyGameObjectManager>();
	nutty_Input = std::make_unique<NuttyInput>(wHnd);
	nutty_FileLoader = std::make_unique<NuttyFileLoader>();
	nutty_ShaderManager = std::make_unique<NuttyShaderManager>();
	nutty_CameraSystem = std::make_unique<NuttyCameraSystem>(nutty_ECS.get(),nutty_Input.get());
	nutty_Renderer = std::make_unique<NuttyRendererBGFX>(wHnd,nutty_ECS.get(), nutty_ShaderManager.get(), nutty_CameraSystem.get());
	nutty_TextureLoader = std::make_unique<NuttyTextureLoader>(nutty_FileLoader.get());
	nutty_ResourceManager = std::make_unique<NuttyResourceManager>(nutty_ECS.get(), nutty_Renderer.get(), nutty_TextureLoader.get());
	nutty_Physics = std::make_unique<NuttyPhysics>(nutty_ECS.get(),nutty_ResourceManager.get(),nutty_gameObjectManager.get(), 64 * 1024 * 1024);
	nutty_transformer = std::make_unique<NuttyTransformer>(nutty_ECS.get(),nutty_Physics.get(),nutty_ResourceManager.get());
	nutty_SceneManager = std::make_unique<NuttySceneManager>();
	nutty_system = std::make_unique<NuttySystem>();
	nutty_ImGui = std::make_unique<NuttyImGui>(nutty_Renderer.get(),nutty_transformer.get(), wHnd);
	nutty_EditorSystem = std::make_unique<NuttyEditorSystem>(nutty_ECS.get());
	nutty_PlayerSystem = std::make_unique<NuttyPlayerSystem>();
	nutty_TimeManager = std::make_unique<NuttyTimeManager>();
	//nutty_Logger = std::make_unique<Logger>();
	contextSwapAllowed = false;
	contextChanged = false;
	currentState = Nutty::EngineState::GAME_STATE;
}

Nutty::NuttyCore::~NuttyCore()
{

}



void Nutty::NuttyCore::Init(float _displayWidth, float _displayHeight, float _renderNearPlane, float _renderFarPlane)
{
	//set up the system pointer thats passed over the dll boundary
	nutty_ECS->Init();
	
	nutty_TimeManager->Init(nutty_ECS.get());
	
	//nutty_PlayerSystem->Init(nutty_ECS.get(), nutty_transformer.get(), nutty_Physics.get(), nutty_Input.get(),nutty_ResourceManager.get(),nutty_CameraSystem.get());
	nutty_PlayerSystem->Init(nutty_ECS.get(), nutty_transformer.get(), nutty_Physics.get(), nutty_Input.get(), nutty_ResourceManager.get(), nutty_CameraSystem.get());
	
	nutty_system->nutty_ECS = nutty_ECS.get();
	nutty_system->nutty_ICameraSystem = nutty_CameraSystem.get();
	nutty_system->nutty_IInput = nutty_Input.get();
	nutty_system->nutty_IRenderer = nutty_Renderer.get();
	nutty_system->nutty_IPhysics = nutty_Physics.get();
	nutty_system->nutty_SceneManager = nutty_SceneManager.get();
	nutty_system->nutty_Transformer = nutty_transformer.get();
	nutty_system->nutty_ResourceManager = nutty_ResourceManager.get();
	nutty_system->nutty_ImGui = nutty_ImGui.get();
	nutty_system->nutty_playerSystem = nutty_PlayerSystem.get();
	nutty_system->nutty_gameObjectManager = nutty_gameObjectManager.get();
	nutty_system->nutty_timeManager = nutty_TimeManager.get();
	//nutty_system->nutty_logger = nutty_Logger.get();


	nutty_EditorSystem->ecs = nutty_ECS.get();
	nutty_EditorSystem->sceneManager = nutty_SceneManager.get();
	nutty_EditorSystem->renderer = nutty_Renderer.get();
	nutty_EditorSystem->gui = nutty_ImGui.get();
	

	//add collision layer mappings 
	nutty_Physics->AddBroadPhaseLayerMapping(CollisionLayers::GROUND, Layers::NON_MOVING);
	nutty_Physics->AddBroadPhaseLayerMapping(CollisionLayers::NON_MOVING, Layers::NON_MOVING);
	nutty_Physics->AddBroadPhaseLayerMapping(CollisionLayers::WALL, Layers::NON_MOVING);
	nutty_Physics->AddBroadPhaseLayerMapping(CollisionLayers::MOVING, Layers::MOVING);
	nutty_Physics->AddBroadPhaseLayerMapping(CollisionLayers::PLAYER, Layers::MOVING);

	//for moving
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::MOVING, CollisionLayers::GROUND, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::MOVING, CollisionLayers::MOVING, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::MOVING, CollisionLayers::NON_MOVING, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::MOVING, CollisionLayers::WALL, true);

	//for player
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::PLAYER, CollisionLayers::MOVING, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::PLAYER, CollisionLayers::NON_MOVING, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::PLAYER, CollisionLayers::GROUND, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::PLAYER, CollisionLayers::WALL, true);
	
	//for non moving
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::NON_MOVING, CollisionLayers::MOVING, true);
	nutty_Physics->AddObjectPairFilterTableEntry(CollisionLayers::NON_MOVING, CollisionLayers::PLAYER, true);


	//create shaders and init any of their parameters
	nutty_Physics->SetGravity({ 0,-9.8,0 });
	nutty_Physics->SetNumCollisionSteps(1);
	nutty_Physics->Init(1024, 0, 1024, 1024);



	nutty_ImGui->SetDisaplaySize(_displayWidth, _displayHeight);
	nutty_ImGui->Init();

	nutty_Renderer->SetRenderWidth(_displayWidth);
	nutty_Renderer->SetRenderHeight(_displayHeight);

	//these would need to be from the camera
	nutty_Renderer->SetPerspectiveNearPlane(_renderNearPlane);
	nutty_Renderer->SetPerspectiveFarPlane(_renderFarPlane);
	
	nutty_Renderer->SetDebug(false);
	nutty_Renderer->SetResourceManager(nutty_ResourceManager.get());


	nutty_gameObjectManager->Init(nutty_system.get());

	nutty_SceneManager->setSystem(nutty_system.get());
	nutty_SceneManager->Init();
	//create shader types
	nutty_ShaderManager->CreateShader<NuttyGUIShader>("ImGuiShader");
	nutty_ShaderManager->CreateShader<BaseShader>("DefaultShader");
	nutty_ShaderManager->CreateShader<NuttyBoundingBoxShader>("BoundsShader");

	nutty_Renderer->Init();

	//after renderer init we can actually load the shader bytecode
	BaseShader* defaultShader = nutty_ShaderManager->GetShader<BaseShader>("DefaultShader");
	defaultShader->loadShaders("GeneratedShaderFiles/dxbc/Vertex.sc.bin", "GeneratedShaderFiles/dxbc/Pixel.sc.bin", nutty_FileLoader.get());
	defaultShader->Init();

	NuttyGUIShader* guiShader = nutty_ShaderManager->GetShader<NuttyGUIShader>("ImGuiShader");
	guiShader->loadShaders("GeneratedShaderFiles/dxbc/Gui_vs.sc.bin", "GeneratedShaderFiles/dxbc/Gui_ps.sc.bin", nutty_FileLoader.get());
	guiShader->Init();
	guiShader->CreateFontAtlasHandle();

	NuttyBoundingBoxShader* boundShader = nutty_ShaderManager->GetShader<NuttyBoundingBoxShader>("BoundsShader");
	boundShader->loadShaders("GeneratedShaderFiles/dxbc/Vertex.sc.bin", "GeneratedShaderFiles/dxbc/Bounds_ps.sc.bin", nutty_FileLoader.get());
	boundShader->Init();

}

void Nutty::NuttyCore::Shutdown()
{
	//nutty_Logger->SetApplicationEnded(true);
}



//runs the Engines main loop
bool Nutty::NuttyCore::Run()
{
	double deltaTime = 0.f;
	double currentTime = 0.f;
	double prevTime = 0.f;
	bool quit = false;

	//Init();

	//load dll file
	gameDLL = LoadLibraryA("Game.dll");

	//create function pointers to a function for creating a game instance and if swap context is enabled, also make one to create an editor instance
	createGameFunc = reinterpret_cast<GameCreate>(GetProcAddress(gameDLL, "createGame"));
	destroyGameFunc = reinterpret_cast<GameDestroy>(GetProcAddress(gameDLL, "destroyGame"));
	

	if (contextSwapAllowed) 
	{
		editorDLL = LoadLibraryA("NuttyEditor.dll");
		createEditorFunc = reinterpret_cast<EditorCreate>(GetProcAddress(editorDLL, "createEditor"));
		destroyEditorFunc = reinterpret_cast<EditorDestroy>(GetProcAddress(editorDLL, "destroyEditor"));

	}

	CreateApp();
	
	//after app init, optimise physics broadphase as bodies would have been added
	nutty_Physics->OptimiseBroadPhase();

	while (!quit)
	{
		//prevTime = currentTime;
		//currentTime = SDL_GetPerformanceCounter();
		////calculate delta time in seconds
		//deltaTime = (double)((currentTime - prevTime) * 1000 / (double)SDL_GetPerformanceFrequency());
		HandleWindowEvents(&quit);
		nutty_TimeManager->Update();
		//make scene manager sort this all out later

		HandleEngineGUI();
		//nutty_Logger->StartMessageThread();
		nutty_SceneManager->RunCurrentScene(nutty_TimeManager->DeltaTime());
		//nutty_Logger->EndMessageThread();


		//if (contextSwapAllowed && contextChanged) 
		//{
		//	SwapContext();
		//	contextChanged = false;
		//}
		//ensures old values arent maintained
		nutty_Input->setKey(0);
	}

	if (!window)
	{
		SDL_LogError(SDL_LOG_CATEGORY_ERROR, "COULDNT CREATE WINDOW %s\n", SDL_GetError());
	}

	DestroyCurrentApp();
	nutty_ECS->Clear();
	nutty_ECS.release();

	if(gameDLL)
		FreeLibrary(gameDLL);
	
	if(contextSwapAllowed && editorDLL)
		FreeLibrary(editorDLL);

	return true;
}

void Nutty::NuttyCore::Reset() 
{
	//reset all systems
	nutty_SceneManager->UnregisterScenes();
	nutty_Physics->Reset();
	nutty_Renderer->Reset();
	nutty_ResourceManager->Reset();
}

void Nutty::NuttyCore::DestroyCurrentApp()
{
	//before destroying app, shut the app down

	if (currentApp)
	{
		currentApp->Shutdown();

		switch (currentState)
		{
		case Nutty::EngineState::GAME_STATE:
			destroyGameFunc(currentApp);
			break;
		case Nutty::EngineState::EDITOR_STATE:
			destroyEditorFunc(currentApp);
			break;
		}

		currentApp = nullptr;
	}
}

void Nutty::NuttyCore::CreateApp()
{
	if (!currentApp)
	{
		switch (currentState)
		{
		case Nutty::EngineState::GAME_STATE:
			currentApp = createGameFunc(nutty_system.get());
			break;
		case Nutty::EngineState::EDITOR_STATE:
			currentApp = createEditorFunc(nutty_EditorSystem.get());
			break;
		}
		currentApp->Init(nutty_ECS->GetMetaContext());
	}
}

void Nutty::NuttyCore::AllowContextSwapping(bool _state)
{
	contextSwapAllowed = _state;
}

void Nutty::NuttyCore::HandleWindowEvents(bool* _quit)
{
	SDL_Event event;
	int w;
	int h;
	bool handled = false;
	//used initialy then event for resizing will takeover on a window resize
	SDL_GetWindowSize(window, &w, &h);
	nutty_Input->SetWindowDimensions(w, h);

	while (SDL_PollEvent(&event))
	{
		ImGui_ImplSDL3_ProcessEvent(&event);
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

			nutty_Input->SetWindowDimensions(w, h);
			SDL_SetWindowSize(window, w, h);
			nutty_Renderer->SetRenderHeight(h);
			nutty_Renderer->SetRenderWidth(w);
			nutty_ImGui->SetDisaplaySize(w, h);
			nutty_ImGui->ResizeGui();
			nutty_Renderer->resize();
		}	//tell renderer new dimensions of the window and other dependant classes
			break;

		case::SDL_EVENT_KEY_DOWN:
			
			//find the keycode of the key pressed, pass to input
			SDL_Keycode code;

			code = event.key.scancode;
			nutty_Input->setKey(code);

			break;
		
		case::SDL_EVENT_WINDOW_FOCUS_GAINED:
			//call functions that rely on window focus
			nutty_Input->SetWindowFocused(true);

			//SDL_SetWindowRelativeMouseMode(window, true);

			break;

		case::SDL_EVENT_WINDOW_FOCUS_LOST:
			//event when window is out of focus
			nutty_Input->SetWindowFocused(false);
			//SDL_SetWindowRelativeMouseMode(window, false);

			break;
		case::SDL_EVENT_MOUSE_MOTION:
			{
				//event when mouse is moved
				float xPos = event.motion.xrel;
				float yPos = event.motion.yrel;
				nutty_Input->SetRelativeMousePositions(xPos,yPos);
				handled = true;
			
			}
			break;

		}
	}
	
}

//send any GUI elements using NuttyGui
void Nutty::NuttyCore::HandleEngineGUI()
{
	////if context swapping is enabled
	//if (contextSwapAllowed) 
	//{
	//	//display the imgui UI with the button for changing engine state
	//	nutty_ImGui->NuttyGUIBegin("EngineContextPanel");
	//	if (nutty_ImGui->NuttyGUICreateButton("SwapContext")) 
	//	{
	//		switch (currentState)
	//		{
	//			case EngineState::GAME_STATE:
	//				PrepareSwapContext(EngineState::EDITOR_STATE);
	//				break;
	//			case EngineState::EDITOR_STATE:
	//				PrepareSwapContext(EngineState::GAME_STATE);
	//				break;
	//		}

	//	}
	//	
	//	nutty_ImGui->NuttyGUIEnd();
	//}

	//nutty_ImGui->NuttyGUIBegin("DEBUG:");

	//	std::string dtString = "DeltaTime" + std::to_string(nutty_TimeManager->DeltaTime());
	//	nutty_ImGui->NuttyGUICreateText(dtString.c_str());

	//nutty_ImGui->NuttyGUIEnd();


}

//void Nutty::EngineApp::PrepareSwapContext(EngineState _state)
//{
//	newState = _state;
//	contextChanged = true;
//}

void Nutty::NuttyCore::SwapContext()
{
	Reset();
	DestroyCurrentApp();
	nutty_ECS->Clear();
	currentState = newState;
	CreateApp();
}


//needed as linker will prevent calling of constructor outside the dll file
extern "C" __declspec(dllexport)Nutty::NuttyCore* CreateCore(SDL_Window* _window) 
{
	return new Nutty::NuttyCore(_window);
}

extern "C" __declspec(dllexport)void DestroyCore(Nutty::INuttyCore* _core)
{
	delete _core;
}