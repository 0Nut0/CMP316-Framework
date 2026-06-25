#pragma once
//unlike the game this should refer to thwe actua lconcrete versions of each system to maximise functionality for the editor
#include "SharedInterfaces/IEngine.h"
#include "PrivateInterfaces/INuttyRenderer.h"
#include "PrivateInterfaces/INuttyGui.h"
namespace Nutty
{
	class NuttyECS;
	class NuttySceneManager;
	//struct INuttyGui;
	struct NuttyEditorSystem
	{
		NuttyECS* ecs;
		NuttyIEngine* engine;
		NuttySceneManager* sceneManager;
		INuttyRenderer* renderer;
		INuttyGui* gui;
	};
}