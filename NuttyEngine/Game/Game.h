
#include "vector"
#include "SharedInterfaces/IGame.h"
#include <memory>
#include "Components/TransformComponent.h"
#include "Components/MeshComponent.h"
#include <iostream>
#include "Scenes/Level/LevelScene.h"

enum class Scene : int
{
	LevelScene,
};


namespace Nutty
{
	class Game : public IGame  
	{ 
	public:
		
		Game(Nutty::NuttySystem* _system);

		void Init() override;
	
	private:
		//passed in by the engine
		Nutty::NuttySystem* system;
	private:
		//game specific ONLY CHANGE THESE : 
		LevelScene* level;
	};
};