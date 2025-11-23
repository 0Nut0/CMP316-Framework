
#pragma once 

#include <map>
#include "Scene.h"

enum class Scene;

namespace Nutty 
{
	class NuttySceneManager 
	{
	public:
			
		NuttySceneManager();

		void Init(std::map<Scene,NuttyScene*>* _scenes);
		void SetScene(Scene _scene);

		void RunCurrentScene(float _dt);
	private:

		Scene scene;

		std::map<Scene, NuttyScene*>* gameScenes;
	};
}