#include "PlayerSystem.h"
//#include "Components/PhysicsComponent.h"
//#include "Components/TransformComponent.h"
#include "PrivateInterfaces/IResourceManager.h"
#include "PrivateInterfaces/NuttyICameraSystem.h"
#include "PrivateInterfaces/NuttyITransformer.h"
#include "NuttyPlayerController.h"
namespace Nutty 
{
	NuttyPlayerSystem::NuttyPlayerSystem()
	{

	}
	NuttyPlayerSystem::~NuttyPlayerSystem()
	{

	}
	void NuttyPlayerSystem::Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics , NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem)
	{
		ecs = _ecs;
		transformSystem = _transformSystem;
		physics = _physics;
		input = _input;
		resourceSystem = _resourceSystem;
		camSystem = _cameraSystem;
	}
	void NuttyPlayerSystem::Shutdown()
	{
		//cleanup any player controller instances
		for (auto* it : playerControllers) 
		{
			delete it;

		}
		playerControllers.clear();

	}
	void NuttyPlayerSystem::HandleInput()
	{
		//handle input of all controllers
		for (auto& it : playerControllers) 
		{
			it->HandleInput();
		}
	}
	void NuttyPlayerSystem::Update(float _dt)
	{
		//update player controllers
		for (auto& it : playerControllers) 
		{
			it->Update(_dt);
		}
	}
	void NuttyPlayerSystem::SetPosition(glm::vec3 _position)
	{
		transformSystem->SetEntityPosition(_position, playerEntity);
	}
	void NuttyPlayerSystem::SetRotation(glm::vec3 _rotation)
	{
		transformSystem->SetEntityRotation(_rotation, playerEntity);
	}
	void NuttyPlayerSystem::SetScale(glm::vec3 _scale)
	{
		transformSystem->SetEntityScale(_scale, playerEntity);
	}



	NuttyEntity& NuttyPlayerSystem::GetPlayerEntity()
	{
		return playerEntity;
	}
}