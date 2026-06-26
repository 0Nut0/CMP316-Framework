#pragma once

#include "SharedInterfaces/IGame.h"
#include "Scenes/Level/LevelScene.h"

enum class Scene : int
{
	Level,
};



namespace Nutty
{
	//class LevelScene;
	struct NuttySystem;
	class Game : public IGame  
	{ 
	public:
		
		Game(Nutty::NuttySystem* _system);
		~Game();
		void Init() override;
	
	private:
		//passed in by the engine
		Nutty::NuttySystem* system;
	private:
		//game specific ONLY CHANGE THESE : 
		//LevelScene* level;
		LevelScene* level;
	};
};