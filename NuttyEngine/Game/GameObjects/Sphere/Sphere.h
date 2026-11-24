#pragma once

#include <Systems/GameObjectManager/GameObject.h>

class Sphere : public Nutty::NuttyGameObject
{
public:
	using NuttyGameObject::NuttyGameObject;

	void Init() override;
	virtual void OnUpdate(float _dt) override;
	virtual void OnCollisionEnter(entt::entity _other) override;
private:
};