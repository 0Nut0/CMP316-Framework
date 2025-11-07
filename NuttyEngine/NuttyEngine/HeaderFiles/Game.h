#include "vector"
#include "IGame.h"
#include "IInput.h"
#include <memory>
#include "ECS.h"
#include "ID3D11Renderer.h"
#include "TransformComponent.h"
//class ID3D11Renderer;
#include <iostream>
namespace Nutty
{
	enum CurrentScene
	{
		SCENE_1
	};
	class Game : public IGame  
	{ 
	public:
		
		Game(Nutty::ID3D11Renderer* _renderer, Nutty::IInput* _input, NuttyECS* _ecs);
		~Game();

		void HandleInput(float dt) override;
		void update(float dt) override;
		void init() override;
		

			

	

	private:
		//make container of scene objects and it can be indexed by the current scene
		ID3D11Renderer* rInterface;
		IInput* input;
		NuttyECS* ecs;

		entt::registry world;
	};
};