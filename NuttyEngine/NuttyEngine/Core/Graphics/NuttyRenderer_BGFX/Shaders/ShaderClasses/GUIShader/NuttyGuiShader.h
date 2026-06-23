#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"

namespace Nutty 
{
	class NuttyGUIShader : public BaseShader 
	{
	public:
		NuttyGUIShader();
		~NuttyGUIShader();

		void SubmitToRenderer(NuttyResourceInfoComponent* _resourceInfo, NuttyMesh* _mesh, NuttyMaterial* _material,int stream) override;
		void SetVertexLayout(const bgfx::VertexLayout& _layout);
		void CreateFontAtlasHandle();
	private:
		bgfx::VertexLayout layout;
		bgfx::TransientVertexBuffer tVBuffer;
		bgfx::TransientIndexBuffer tIBuffer;
		bgfx::TextureHandle fontAtlas;
	};
}