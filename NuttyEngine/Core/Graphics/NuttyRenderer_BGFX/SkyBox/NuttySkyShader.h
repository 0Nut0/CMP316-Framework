#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"
namespace bgfx 
{
	class TextureHandle;
}
namespace Nutty 
{
	class NuttyResourceManager;
	class NuttySkyShader : public BaseShader
	{
	public:
		NuttySkyShader();
		~NuttySkyShader();
		void SetSkyTexture(bgfx::TextureHandle _handle);
		//void RenderSky(NuttyResourceManager* _manager);
		void SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, bgfx::ViewId _view) override;

	private:
	};
}