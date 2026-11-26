#pragma once 
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"

namespace Nutty 
{
	class LineShader : public BaseShader 
	{
	public:
		LineShader();
		~LineShader();
		
		void SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, bgfx::ViewId _view) override;
	private:

	};
}