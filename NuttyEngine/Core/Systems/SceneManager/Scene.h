#pragma once 
#include <string>
namespace Nutty 
{
	class NuttyECS;
	class NuttySystem;
	class NuttyScene 
	{
	public:
		NuttyScene(NuttySystem* _system): system(_system) {}
		virtual ~NuttyScene() = default;

		virtual void Init() {}
		virtual void HandleInput(float _dt) {}
		virtual void Update(float dt) {}
		virtual void Render() {}
		virtual void Shutdown() {}
		virtual void HandleGUI() {}

	protected:
		NuttySystem* system;
	};
}


