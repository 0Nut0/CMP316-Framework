#pragma once
#include "Graphics/NuttyRenderer_BGFX/Shaders/ShaderClasses/BaseShader/BaseShader.h"


namespace Nutty 
{
	class NuttyBoundingBoxShader : public BaseShader
	{
	public:
	
		NuttyBoundingBoxShader();
		~NuttyBoundingBoxShader();
		void submitToRenderer(int _view, NuttyMesh* _mesh);

	private:
	};
}