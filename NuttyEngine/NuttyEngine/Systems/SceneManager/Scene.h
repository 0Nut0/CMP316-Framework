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
		virtual ~NuttyScene() = default;

		virtual void Init() = 0;
		virtual void HandleInput(float _dt) = 0;
		virtual void Update(float dt) = 0;
		virtual void Render() = 0;

	protected:
		Nutty::NuttySystem* nutty_System;

	};
}


