#include "NuttySkyShader.h"

namespace Nutty 
{
	NuttySkyShader::NuttySkyShader() : BaseShader()
	{
	}

	NuttySkyShader::~NuttySkyShader()
	{
	}

	void NuttySkyShader::SetSkyTexture(bgfx::TextureHandle _handle)
	{
		//get the single texture instance for the sky
	}

	void NuttySkyShader::SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, bgfx::ViewId _view)
	{
		//get the sky shape from the resource manager and submit it alongside the sky texture to the renderer




	}


}
