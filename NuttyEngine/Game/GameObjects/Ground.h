#pragma once
#include "Systems/GameObjectManager/GameObject.h"

class Ground : public Nutty::NuttyGameObject 
{
public:
	using NuttyGameObject::NuttyGameObject;
	
	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;


private:

};