

//interface class to be used by dll file
#pragma once
#include "d3d11.h"
#include "InstanceData.h"
#include "entt/entt.hpp"

namespace Nutty 
{
	class MeshComponent;
	class NuttyEntity;
	struct GraphicsContext 
	{
		ID3D11DeviceContext* deviceContext;
		ID3D11Device* device;
	};
	class ID3D11Renderer 
	{
	public:


		virtual GraphicsContext* GetGraphicsContext() = 0;
		virtual void beginScene() = 0;
		virtual void endScene() = 0;
		virtual void SetWindowDimensions(float x, float y) = 0;
		virtual D3D11_VIEWPORT GetViewport() = 0;
		virtual void render(entt::registry* _reg) = 0;
		virtual ~ID3D11Renderer() = default;


	};
}