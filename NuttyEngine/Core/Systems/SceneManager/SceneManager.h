
#pragma once 
#include "PrivateInterfaces/NuttyISceneManager.h"
#include <map>
#include <vector>
#include <memory>

#include "Engine/Export.h"

//#include "../Game/Scenes/Scenes.h"

namespace Nutty 
{
	class NuttySystem;
	class  NuttySceneManager : public ISceneManager
	{
	public:
			
		NuttySceneManager();
		~NuttySceneManager();

		void Init();
		void Reset();

		template<typename T>
		requires std::derived_from<T,NuttyScene>
		void EXPORT SetScene(Scenes _int);
		
		void setSystem(NuttySystem* system);

		void HandleInput(float _dt) override;

		void Update(float _dt) override;
		void FixedUpdate(float _dt) override;

		void RunCurrentScene(float _dt);
		void RegisterScene(Scenes _scene);
	private:

		Scenes scene;

		//std::map<Scene, NuttyScene*> gameScenes;
		//std::vector<NuttyScene*> scenes;
		std::unique_ptr<NuttyScene> currentScene;

		std::map<Scenes, NuttyScene*> registeredScenes;

		NuttySystem* system;

		float fixedDeltaTime;
	};
}