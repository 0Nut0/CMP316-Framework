#pragma once

#include "PrivateInterfaces/INuttyRenderer.h"
#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "PrivateInterfaces/IInput.h"
#include "PrivateInterfaces/NuttyISceneManager.h"
#include "PrivateInterfaces/NuttyITransformer.h"
#include "PrivateInterfaces/IResourceManager.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include "PrivateInterfaces/INuttyGui.h"
#include "SharedInterfaces/NuttyIECS.h"
#include "SharedInterfaces/INuttyTimeManager.h"

//context structure for all engine systems, passed over to the game on creation
namespace Nutty 
{
	class NuttyGameObjectManager;
	class NuttyPlayerSystem;
	class NuttySceneManager;
	struct NuttySystem
	{
		IRenderer* nutty_IRenderer;
		IPhysics* nutty_IPhysics;
		ICameraSystem* nutty_ICameraSystem;
		IECS* nutty_ECS;
		IInput* nutty_IInput;
		NuttySceneManager* nutty_SceneManager;
		ITransformer* nutty_Transformer;
		IResourceManager* nutty_ResourceManager;
		IGui* nutty_ImGui;
		NuttyPlayerSystem* nutty_playerSystem;
		NuttyGameObjectManager* nutty_gameObjectManager;
		ITimeManager* nutty_timeManager;

	};
}