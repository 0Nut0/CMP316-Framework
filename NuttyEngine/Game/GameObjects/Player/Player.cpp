#include "Player.h"
#include "Components/NuttyPlayerComponent.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "PlayerController/FPSPlayerController.h"
Player::Player(const std::string& _name, Nutty::NuttySystem* _system) : NuttyGameObject(_system, _name)
{
	
}

Player::~Player()
{

}

void Player::Init()
{
	//register components associated with a player
	//Nutty::NuttyPlayerComponent* playerInfo = system->nutty_ECS->AddComponent<Nutty::NuttyPlayerComponent>(entity);

	//playerInfo->canMove = true;
	//playerInfo->Health = 100.f;
	//playerInfo->jumpForce = 20.f;
	//playerInfo->moveSpeed = 2.f;
	//playerInfo->state = Nutty::PlayerState::ALIVE;
	//system->nutty_playerSystem->CreatePlayerEntity()

	Nutty::HealthComponent* healthComponent = system->nutty_ECS->AddComponent<Nutty::HealthComponent>(entity);
	
	//set player data using player controller

	system->nutty_playerSystem->CreatePlayerControllerInstance<FPSPlayerController>(entity);



}

void Player::OnUpdate(float _dt)
{
	//specific player code for game

}

void Player::OnCollisionEnter(entt::entity _other)
{
	//Nutty::NuttyEntity* entity = system->nutty_ECS->GetComponent<Nutty::NuttyEntity>(_other);
	
	
	//get physics component of other entity
	Nutty::NuttyPhysicsComponent* physics = system->nutty_ECS->GetComponent<Nutty::NuttyPhysicsComponent>(_other);

	//check its object layer
	if (physics->layer == ObjectLayers::GROUND) 
	{
		//make sure the player is grounded 
		FPSPlayerController* controller = system->nutty_playerSystem->GetPlayerControllerInstance<FPSPlayerController>(entity);

		controller->SetGrounded(true);
	}

	

}
