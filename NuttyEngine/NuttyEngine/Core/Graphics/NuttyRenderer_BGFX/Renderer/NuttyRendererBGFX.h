#pragma once

#include "Graphics/INuttyRenderer.h"

struct SDL_Window;

namespace Nutty 
{

	//https://bkaradzic.github.io/bgfx/build.html#quick-start bgfx quick start guide


	class NuttyRendererBGFX : public INuttyRenderer
	{
	public:

		NuttyRendererBGFX();
		NuttyRendererBGFX(SDL_Window* _whnd);
		~NuttyRendererBGFX();

		void Init();
		void Shutdown();

		void Render(entt::registry* _reg) override;


	private:
		
	};
}