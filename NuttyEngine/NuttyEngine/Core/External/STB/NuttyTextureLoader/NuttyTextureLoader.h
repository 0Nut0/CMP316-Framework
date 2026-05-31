#pragma once
#include "bgfx/bgfx.h"
#include "External/TinyDDS/tinyddsloader.h"
#include <map>
#include "ResourceManager/ResourcePointer.h"
namespace Nutty 
{
	struct NuttyMaterial;
	
	class NuttyTextureLoader 
	{
	public:
		NuttyTextureLoader();
		~NuttyTextureLoader();

		bgfx::TextureHandle LoadTexture(const char* _fileLocation, int textureWidth,int textureHeight);
	
	private:
	};
}