#pragma once
#include <string>
//#include "SceneManager/Scene.h"
namespace bgfx 
{
	struct TextureHandle;
}
namespace Nutty
{
	class NuttyScene;
	class NuttyISceneManager 
	{
	public:
		virtual void RegisterScene(NuttyScene* _scenePtr) = 0;
		virtual void SetScene(int _int ) = 0;
		virtual void UnregisterScenes() = 0;

		//virtual void CreateLight() = 0;
		//virtual void RemoveLight() = 0;

		//virtual void RemoveSky() = 0;



		virtual ~NuttyISceneManager() = default;
	};

}