#include "Game.h"
#include "ID3D11Renderer.h"

Nutty::Game::Game(ID3D11Renderer* _rInterface, ICamera* _iCam,ICube* _cube)
{
	rInterface = _rInterface;
	cam = _iCam;
	cube = _cube;

	
}


Nutty::Game::~Game() 
{
	
}
void Nutty::Game::init() 
{

	D3D11_VIEWPORT vp = rInterface->GetViewport();


	cam->Init(1, 100, 120, (vp.Width / vp.Height));
	cam->SetPosition({ 0.f,0.f,-100.f });
	cam->SetRotation({0.f,0.f,0.f});
}



void Nutty::Game::update(float dt) 
{
	//calls the run function for the current scene of the game	
	rInterface->beginScene();
	


	cam->Update(dt);

	InstanceData* dat = cube->GetInstanceData();
	dat->position = { 0.f,0.f,100.f };
	DirectX::XMMATRIX world,view,projection,scale;
	
	view = cam->GetViewMat();
	projection = cam->GetOrthoMat();
	world = DirectX::XMMatrixIdentity();
	scale = DirectX::XMMatrixScaling(0.1, 0.1, 0.1);
	world *=  DirectX::XMMatrixTranslation(dat->position.x, dat->position.y, dat->position.z) * scale;

	dat->OrthoMatrix = projection;
	dat->WorldMatrix = world;
	dat->viewMatrix = view;
	rInterface->render(dat);


	rInterface->endScene();
}







extern "C" __declspec(dllexport) Nutty::Game* createGame(ID3D11Renderer* renderer ,ICamera* iCam, Nutty::ICube* cube) 
{
	return new Nutty::Game(renderer,iCam,cube);
}

extern "C" __declspec(dllexport) void destroyGame(Nutty::Game* game) 
{
	delete game;
}

