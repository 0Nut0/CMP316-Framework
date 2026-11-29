#pragma once
//unlike the game this should refer to thwe actua lconcrete versions of each system to maximise functionality for the editor
#include "PrivateInterfaces/INuttyRenderer.h"
#include "PrivateInterfaces/INuttyGui.h"
#include "SharedInterfaces/NuttyIECS.h"
namespace Nutty
{
	class NuttyECS;
	class NuttySceneManager;
	//struct INuttyGui;
	struct EditorSystem
	{
		IECS* ecs;
		NuttySceneManager* sceneManager;
		IRenderer* renderer;
		IGui* gui;
	};
}