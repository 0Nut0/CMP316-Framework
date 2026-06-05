#pragma once 
#include <string>
namespace Nutty 
{
	class NuttyECS;
	class NuttySystem;
	class NuttyScene 
	{
	public:
		NuttyScene(Nutty::NuttySystem* _system) : nutty_System(_system){}
		~NuttyScene() {}

		virtual void Init() {}
		virtual void HandleInput(float _dt) {}
		virtual void Update(float dt) {}
		virtual void Render() {}
		virtual void HandleGUI() {}

	protected:
		Nutty::NuttySystem* nutty_System;

	};
}


