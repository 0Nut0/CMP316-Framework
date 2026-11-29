#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"


namespace Nutty 
{
	class BoundingBoxShader : public BaseShader
	{
	public:
	
		BoundingBoxShader();
		~BoundingBoxShader();
		void SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, int _view);

	private:
	};
}