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
	class NuttyFileLoader;

	class NuttyTextureLoader 
	{
	public:
		NuttyTextureLoader(NuttyFileLoader* _fileLoader);
		~NuttyTextureLoader();

		bgfx::TextureHandle LoadTexture(const std::string& _fileLocation, int textureWidth,int textureHeight);
	
	private:
		NuttyFileLoader* fileLoader;
	};
}