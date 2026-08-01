#pragma once

#include "SharedInterfaces/INuttyApp.h"
#include "Scenes/Level/LevelScene.h"

enum class Scene : int
{
	Level,
};



namespace Nutty
{
	//class LevelScene;
	struct NuttySystem;
	class Game : public INuttyApp  
	{ 
	public:
		
		Game(Nutty::NuttySystem* _system);
		~Game();
		void Init(entt::meta_ctx* _meta) override;
		void Shutdown() override;
	
	private:
		//passed in by the engine
		Nutty::NuttySystem* system;
	private:
		//game specific ONLY CHANGE THESE : 
		//LevelScene* level;
		LevelScene* level;
	};
};