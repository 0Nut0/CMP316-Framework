#pragma once
#include "Systems/GameObjectManager/GameObject.h"

#include "Systems/PlayerSystem/QueuedData.h"
#include "Systems/PlayerSystem/PlayerState.h"
class Player : public Nutty::NuttyGameObject 
{
public:
	Player(const std::string& _name, Nutty::NuttySystem* _system);
	~Player();

	void Init() override;
	void OnUpdate(float _dt)override;
	void OnCollisionEnter(entt::entity _other) override;
private:
	Nutty::PlayerState playerState;
	Nutty::QueuedPlayerData queuedData;
};