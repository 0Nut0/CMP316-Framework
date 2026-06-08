

//interface class to be used by dll file
#pragma once
#include "External/entt/entt.hpp"

namespace Nutty 
{
	class INuttyRenderer 
	{
	public:
		virtual void Render(entt::registry* _reg) = 0;
		virtual void BeginImGui() = 0;
		virtual ~INuttyRenderer() = default;
	};
}