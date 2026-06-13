#include "NuttyTextureLoader.h"
#include "bgfx/bgfx.h"
#include "bx/file.h"
#include "ResourceManager/NuttyFileLoader.h"



Nutty::NuttyTextureLoader::NuttyTextureLoader(NuttyFileLoader* _fileLoader)
{
	fileLoader = _fileLoader;
}

Nutty::NuttyTextureLoader::~NuttyTextureLoader()
{

}

bgfx::TextureHandle Nutty::NuttyTextureLoader::LoadTexture(const char* _fileLocation, int textureWidth, int textureHeight)
{
	//checking that the filepath is not empty or null value
	if (_fileLocation && _fileLocation[0] == '\0')
	{
		return bgfx::TextureHandle();
	}
	bgfx::TextureHandle loadedTexture(bgfx::kInvalidHandle);
	bgfx::TextureFormat textureFormat;
	bgfx::TextureInfo* textureInfo = nullptr;

	std::string fullPath = "Assets/" + (std::string)_fileLocation;

	bx::FilePath filepath;
	filepath.set(fullPath.c_str());

	fileLoader->LoadFile(&filepath);

	const bgfx::Memory* imageDataMem = fileLoader->GetLoadedFile();

	
	loadedTexture = bgfx::createTexture(imageDataMem,BGFX_TEXTURE_NONE | BGFX_SAMPLER_NONE, 0, textureInfo);



	return loadedTexture;

}

