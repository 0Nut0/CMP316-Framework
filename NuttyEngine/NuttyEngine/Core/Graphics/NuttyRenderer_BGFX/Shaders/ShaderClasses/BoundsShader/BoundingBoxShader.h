#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"


namespace Nutty 
{
	class NuttyBoundingBoxShader : public BaseShader
	{
	public:
	
		NuttyBoundingBoxShader();
		~NuttyBoundingBoxShader();
		void SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, int _view);

	private:
	};
}