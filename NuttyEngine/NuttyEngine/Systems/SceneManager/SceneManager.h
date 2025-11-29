
#pragma once 

#include <map>
#include "Scene.h"
#include "Game.h"
enum class Scene;

namespace Nutty 
{
	class NuttySceneManager 
	{
	public:
			
		NuttySceneManager();

		void Init();
		void Reset();
		void SetScene(Scene _scene);
		void AddSceneObject(NuttyScene* _nutty_Scene, Scene _scene);

		void RunCurrentScene(float _dt);
	private:

		Scene scene;

		std::map<Scene, NuttyScene*> gameScenes;
	};
}