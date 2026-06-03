#pragma once

#include <string>
#include <map>
//#define TINYDDSLOADER_IMPLEMENTATION
//#include "External/TinyDDS/tinyddsloader.h"

namespace bx 
{
	struct AllocatorI;
	struct FileReaderI;
	class FileReader;
}
namespace bgfx
{
	class TextureHandle;
}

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
		bx::AllocatorI* alloc;
		bx::FileReaderI* opener;
		bx::FileReader* fileReader;

	};
}