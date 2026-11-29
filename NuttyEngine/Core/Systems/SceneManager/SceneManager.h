
#pragma once 
#include "PrivateInterfaces/NuttyISceneManager.h"
#include <map>
#include <vector>
#include <memory>

#include "Engine/Export.h"
#include <functional>

//#include "../Game/Scenes/Scenes.h"

namespace Nutty 
{
	class NuttySystem;
	class NuttySceneManager
	{
	public:
			
		NuttySceneManager();
		~NuttySceneManager();

		void Init();
		void Reset();

		void EXPORT SetScene(Scenes _int);
		
		template<typename T>
		requires std::derived_from<T,NuttyScene>
		void RegisterScene(Scenes _scene) 
		{
			//construct a lambda function that will act as the scenes constructor
			auto constructor = [&]()
				{
					return new T(system);
				};

			//add constructor to the scenes container
			registeredScenes[_scene] = constructor;
		};

		void setSystem(NuttySystem* system);

		void HandleInput(float _dt);
		void FixedHandleInput();
		void Update(float _dt);
		void FixedUpdate(float _dt);

		void RunCurrentScene(float _dt);

		void ResetSystems();
	private:

		Scenes scene;

		//std::map<Scene, NuttyScene*> gameScenes;
		//std::vector<NuttyScene*> scenes;
		std::unique_ptr<NuttyScene> currentScene;

		std::map<Scenes, std::function<NuttyScene*()>> registeredScenes;

		NuttySystem* system;

		float fixedDeltaTime;
	};
}