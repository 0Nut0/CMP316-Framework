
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
namespace Nutty
{
	enum CurrentScene
	{
		SCENE_1
	};
	class Game : public IGame  
	{ 
	public:
		
		Game(Nutty::ID3D11Renderer* _renderer, Nutty::IInput* _input, NuttyECS* _ecs,Nutty::NuttyIMesher* _meshSystem, Nutty::NuttyICameraSystem* _camSystem);
		~Game();

		void HandleInput(float dt) override;
		void update(float dt) override;
		void Render() override;
		void init() override;
		

			

	

	private:
		//passed by engine
		ID3D11Renderer* rInterface;
		IInput* input;
		NuttyECS* ecs;
		NuttyIMesher* meshSystem;
		NuttyICameraSystem* camSystem;
	private:
		//game specific
	};
};