#pragma once
#include "Systems/GameObjectManager/GameObject.h"

class Ground : public Nutty::NuttyGameObject 
{
public:
	Ground(const std::string& _name, Nutty::NuttySystem* _system);
	~Ground();
	
	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;


private:

};