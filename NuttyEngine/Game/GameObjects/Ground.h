#pragma once
#include "Systems/GameObjectManager/GameObject.h"

class Ground : public Nutty::NuttyGameObject 
{
public:
	Ground(Nutty::NuttySystem* _system, const std::string& _name);
	~Ground();
	
	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;


private:

};