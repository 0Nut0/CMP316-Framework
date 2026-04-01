

//interface class to be used by dll file
#pragma once
#include "d3d11.h"
#include "InstanceData.h"
#include "entt/entt.hpp"

namespace Nutty 
{
	class NuttyID3D11Renderer 
	{
	public:
		virtual void Render(entt::registry* _reg) = 0;
		virtual ~NuttyID3D11Renderer() = default;
	};
}