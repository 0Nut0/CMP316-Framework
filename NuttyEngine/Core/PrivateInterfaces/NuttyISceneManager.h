#pragma once
#include <string>
//#include "SceneManager/Scene.h"
namespace bgfx 
{
	struct TextureHandle;
}

namespace Nutty
{
	enum class Scenes;
	class NuttyScene;
	class ISceneManager 
	{
	public:

		virtual void HandleInput(float _dt) = 0;
		virtual void Update(float _dt) = 0;
		virtual void FixedUpdate(float _dt) = 0;
		
		virtual ~ISceneManager() = default;
	};

}