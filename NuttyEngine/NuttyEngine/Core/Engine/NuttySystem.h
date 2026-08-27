#pragma once


//#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "PrivateInterfaces/INuttyRenderer.h"
#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "PrivateInterfaces/IInput.h"
#include "PrivateInterfaces/NuttyISceneManager.h"
#include "PrivateInterfaces/NuttyITransformer.h"
#include "PrivateInterfaces/IResourceManager.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include "PrivateInterfaces/INuttyGui.h"
#include "SharedInterfaces/IEngine.h"
#include "SharedInterfaces/NuttyIECS.h"
#include "SharedInterfaces/INuttyPlayerSystem.h"
#include "SharedInterfaces/IGameObjectManager.h"

namespace Nutty 
{
	//struct INuttyGui;
	struct NuttySystem
	{
		INuttyRenderer* nutty_IRenderer;
		INuttyPhysics* nutty_IPhysics;
		NuttyICameraSystem* nutty_ICameraSystem;
		INuttyECS* nutty_ECS;
		NuttyIInput* nutty_IInput;
		NuttyISceneManager* nutty_SceneManager;
		NuttyITransformer* nutty_Transformer;
		INuttyResourceManager* nutty_ResourceManager;
		INuttyGui* nutty_ImGui;
		NuttyIEngine* nutty_Engine;
		INuttyPlayerSystem* nutty_playerSystem;
		INuttyGameObjectManager* nutty_gameObjectManager;
	};
}