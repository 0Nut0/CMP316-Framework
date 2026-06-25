#pragma once
#include <string>
//#include "SceneManager/Scene.h"
namespace Nutty
{
	class NuttyScene;
	class NuttyISceneManager 
	{
	public:
		virtual void RegisterScene(NuttyScene* _scenePtr) = 0;
		virtual void SetScene(int _int ) = 0;
		virtual void UnregisterScenes() = 0;
		virtual ~NuttyISceneManager() = default;
	};

}