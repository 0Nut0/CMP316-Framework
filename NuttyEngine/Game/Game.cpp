#include "Game.h"
#include "ID3D11Renderer.h"

Nutty::Game::Game(ID3D11Renderer* _rInterface, ICamera* _iCam,ICube* _cube,IInput* _input)
{
	rInterface = _rInterface;
	cam = _iCam;
	cube = _cube;
	input = _input;
	
}


Nutty::Game::~Game() 
{
	
}
void Nutty::Game::init() 
{

	D3D11_VIEWPORT vp = rInterface->GetViewport();


	cam->Init(0.1f, 1000.f, 120, (vp.Width / vp.Height),vp.Width,vp.Height);
	cam->SetPosition({ 0.f,0.f,-10.f });
	cam->SetRotation({0.f,0.f,0.f});
}

void Nutty::Game::HandleInput(float _dt) 
{
	cam->HandleInput(_dt);
}

void Nutty::Game::update(float dt) 
{
	//calls the run function for the current scene of the game	
	rInterface->beginScene();
	


	cam->Update(dt);

	InstanceData* dat = cube->GetInstanceData();
	dat->position = { 0.f,0.f,0.f };
	DirectX::XMMATRIX world,view,projection,scale,translation;
	
	view = cam->GetViewMat();
	projection = cam->GetOrthoMat();
	scale = DirectX::XMMatrixScaling(500.f, 500.f, 500.f);
	world = DirectX::XMMatrixIdentity();
	translation = DirectX::XMMatrixTranslation(dat->position.x, dat->position.y, dat->position.z);
	world *=  translation * scale;

	dat->OrthoMatrix = projection;
	dat->WorldMatrix = world;
	dat->viewMatrix = view;
	rInterface->render(dat);


	rInterface->endScene();
}







extern "C" __declspec(dllexport) Nutty::Game* createGame(ID3D11Renderer* renderer ,ICamera* iCam, Nutty::ICube* cube,Nutty::IInput* input) 
{
	return new Nutty::Game(renderer, iCam, cube,input);
}

extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}

