
#include "vector"
#include "IGame.h"
#include "IInput.h"
#include <memory>
#include "ID3D11Renderer.h"
#include "TransformComponent.h"
#include "NuttyIMesher.h"
#include "MeshComponent.h"
#include "NuttyICameraSystem.h"
//class ID3D11Renderer;
#include <iostream>
#include "Scenes/Level/LevelScene.h"

enum class Scene : int
{
	LevelScene,
};


namespace Nutty
{
	struct NuttySystem
	{
		Nutty::NuttyID3D11Renderer* nutty_IRenderer;
		Nutty::NuttyICameraSystem* nutty_ICameraSystem;
		Nutty::NuttyECS* nutty_ECS;
		Nutty::NuttyIInput* nutty_IInput;
		Nutty::NuttyIMesher* nutty_IMesher;
		Nutty::NuttyISceneManager* nutty_SceneManager;
	};
	class Game : public IGame  
	{ 
	public:
		
		Game(Nutty::NuttySystem* _system);
		~Game();

		void HandleInput(float dt) override;
		void update(float dt) override;
		void Render() override;
		void Init() override;
	
	private:
		//passed in by the engine
		NuttySystem* nutty_System;
	private:
		//game specific ONLY CHANGE THESE : 
		LevelScene* level;
	};
};