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
//#include "SharedInterfaces/ILogger.h"
//#include "SharedInterfaces/INuttyPlayerSystem.h"


//#include "Systems/GameObjectManager/GameObjectManager.h"

namespace Nutty 
{
	class NuttyGameObjectManager;
	class NuttyPlayerSystem;
	class NuttySceneManager;
	struct NuttySystem
	{
		INuttyRenderer* nutty_IRenderer;
		INuttyPhysics* nutty_IPhysics;
		NuttyICameraSystem* nutty_ICameraSystem;
		INuttyECS* nutty_ECS;
		NuttyIInput* nutty_IInput;
		NuttySceneManager* nutty_SceneManager;
		NuttyITransformer* nutty_Transformer;
		INuttyResourceManager* nutty_ResourceManager;
		INuttyGui* nutty_ImGui;
		NuttyPlayerSystem* nutty_playerSystem;
		NuttyGameObjectManager* nutty_gameObjectManager;
		INuttyTimeManager* nutty_timeManager;
		//ILogger* nutty_logger;

	};
}