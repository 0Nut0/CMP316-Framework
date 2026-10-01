
#pragma once 
#include "PrivateInterfaces/NuttyISceneManager.h"
#include <map>
#include <vector>
#include <memory>
namespace Nutty 
{
	enum class Scene;
	class NuttySystem;
	class NuttySceneManager : public NuttyISceneManager
	{
	public:
			
		NuttySceneManager();
		~NuttySceneManager();

		void Init();
		void Reset();
		void SetScene(int _int) override;
		void setSystem(NuttySystem* system);
		void RegisterScene(NuttyScene* _scenePtr) override;

		void UnregisterScenes() override;
		void RunCurrentScene(float _dt);
		

	private:

		int scene;

		//std::map<Scene, NuttyScene*> gameScenes;
		std::vector<NuttyScene*> scenes;

		NuttySystem* system;

		float fixedDeltaTime;
	};
}