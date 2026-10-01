#pragma once
#include "Systems/GameObjectManager/GameObject.h"

#include "Systems/PlayerSystem/QueuedData.h"
#include "Systems/PlayerSystem/PlayerState.h"

class FPSPlayerController;
class Player : public Nutty::NuttyGameObject 
{
public:
	Player(const std::string& _name, Nutty::NuttySystem* _system);
	~Player();

	void Init() override;
	void OnUpdate(float _dt)override;
	void OnCollisionEnter(entt::entity _other) override;
	glm::vec3 GetVelocity();
private:
	FPSPlayerController* controller;
	Nutty::PlayerState playerState;
	Nutty::QueuedPlayerData queuedData;
};