#pragma once
#include "bgfx/bgfx.h"
#include <map>
#include "ResourceManager/ResourcePointer.h"
//#define TINYDDSLOADER_IMPLEMENTATION
//#include "External/TinyDDS/tinyddsloader.h"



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