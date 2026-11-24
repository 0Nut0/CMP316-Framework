#pragma once
#include "Systems/GameObjectManager/GameObject.h"

class Sky : public Nutty::NuttyGameObject
{
public:
	using NuttyGameObject::NuttyGameObject;

	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;


private:

};