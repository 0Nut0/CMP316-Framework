#pragma once 
#include <string>
namespace Nutty 
{
	class NuttyECS;
	class NuttySystem;
	class NuttyScene 
	{
	public:
		NuttyScene() {}
		virtual ~NuttyScene() = default;

		virtual void Init() {}
		virtual void HandleInput(float _dt) {}
		virtual void Update(float dt) {}
		virtual void Render() {}
		virtual void HandleGUI() {}

	protected:

	};
}


