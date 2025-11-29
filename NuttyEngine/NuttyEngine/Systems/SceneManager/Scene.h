#pragma once 
#include <string>
namespace Nutty 
{
	struct NuttySystem;
}


class NuttyScene 
{
public:
	NuttyScene(Nutty::NuttySystem* _system,std::string _name = "") : nutty_System(_system), name(_name) {}
	virtual ~NuttyScene() = default;

	virtual void Init() = 0;
	virtual void HandleInput(float _dt) = 0;
	virtual void Update(float dt) = 0;
	virtual void Render() = 0;
	std::string GetName() { return name; }

private:
	std::string name;
	Nutty::NuttySystem* nutty_System;

};
