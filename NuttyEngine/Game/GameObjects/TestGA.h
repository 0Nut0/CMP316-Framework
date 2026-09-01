#pragma once

#include "Systems/GameObjectManager/GameObject.h"
#include <iostream>


class TestGA : public Nutty::NuttyGameObject
{
public:

	TestGA(Nutty::INuttyECS* _ecs, const std::string& _name);
	~TestGA();

	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;

private:


};