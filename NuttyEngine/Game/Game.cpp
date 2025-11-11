#include "Game.h"

Nutty::Game::Game(Nutty::ID3D11Renderer* _renderer, Nutty::IInput* _input,NuttyECS* _ecs, Nutty::NuttyIMesher* _meshSystem)
{
	rInterface = _renderer;
	input = _input;
	ecs = _ecs;
	meshSystem = _meshSystem;

	NuttyEntity obj1 = ecs->create("GameObject1");
	std::cout << obj1._name << " Has entity : " << static_cast<uint32_t>(obj1.ent);
	
	if (ecs->AddComponent<Nutty::TransformComponent>(obj1)) 
	{
		std::cout << "Component Added to obj1" << std::endl;		
	}
	if (ecs->AddComponent<Nutty::MeshComponent>(obj1)) 
	{
		std::cout << "MeshComponent Added to obj1" << std::endl;

	}


	auto* t = ecs->GetComponent<Nutty::TransformComponent>(obj1);
	auto* m = ecs->GetComponent<Nutty::MeshComponent>(obj1);

	m->type = MeshType::CUBE;
	m->topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

	meshSystem->CreateMesh(ecs->Registry());

	auto* m2 = ecs->GetComponent<Nutty::MeshComponent>(obj1);



}


Nutty::Game::~Game() 
{


}

void Nutty::Game::init() 
{




}

void Nutty::Game::HandleInput(float _dt) 
{
}

void Nutty::Game::update(float dt) 
{
	//calls the run function for the current scene of the game	
	
}

void Nutty::Game::Render() 
{
	rInterface->beginScene();

	rInterface->render(ecs->Registry());


	rInterface->endScene();
}




//create game on the DLL's heap
extern "C" __declspec(dllexport) Nutty::Game* createGame(Nutty::ID3D11Renderer* renderer ,Nutty::IInput* input, Nutty::NuttyECS* _ecs, Nutty::NuttyIMesher* _meshSystem)
{
	return new Nutty::Game(renderer,input,_ecs,_meshSystem);
}
//delete the Game in the DLL's heap
extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}

