#pragma once
#include <string>
namespace Nutty 
{
	class Component
	{
	public:
		//Component();
		virtual void HandleInput(float dt) = 0;
		virtual void Update(float dt) = 0;
		virtual ~Component() = default;

	protected:
		std::string name;
	};
}