#pragma once

#include "Systems/GameObjectManager/GameObject.h"
#include <iostream>


class TestGA : public Nutty::NuttyGameObject
{
public:
	//TestGA(Nutty::NuttyECS* _ecs , const std::string& _name);
	//~TestGA();

	//TestGA(Nutty::NuttyECS* _ecs, const std::string& _name) : Nutty::NuttyGameObject(_ecs,_name)
	//{
	//	std::cout << " I AM TEST GAME OBJECT" << std::endl;
	//}

	//~TestGA()
	//{

	//}

	//inline void Init() override
	//{
	//	NuttyGameObject::Init();
	//}

	//inline void OnUpdate(float _dt) override
	//{
	//	NuttyGameObject::OnUpdate(_dt);
	//}

	//inline void OnCollisionEnter(entt::entity _other) override
	//{
	//	NuttyGameObject::OnCollisionEnter(_other);
	//}
	TestGA(Nutty::INuttyECS* _ecs, const std::string& _name);
	~TestGA();

	void Init() override;
	void OnUpdate(float _dt) override;
	void OnCollisionEnter(entt::entity _other) override;

private:


};