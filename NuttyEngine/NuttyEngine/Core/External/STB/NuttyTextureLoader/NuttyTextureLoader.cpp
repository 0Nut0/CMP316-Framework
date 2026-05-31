#include "NuttyTextureLoader.h"


Nutty::NuttyTextureLoader::NuttyTextureLoader()
{
}

Nutty::NuttyTextureLoader::~NuttyTextureLoader()
{

}



bgfx::TextureHandle Nutty::NuttyTextureLoader::LoadTexture(const char* _fileLocation,int textureWidth, int textureHeight)
{
	bgfx::TextureHandle loadedTexture;
	bgfx::TextureFormat textureFormat;
	bgfx::TextureInfo* textureInfo = nullptr;

	tinyddsloader::DDSFile ddsFile;
	ddsFile.Load(_fileLocation);
	
	uint32_t imageSize = ddsFile.GetArraySize();

	const bgfx::Memory* data = bgfx::alloc(imageSize);

	memcpy(data->data, ddsFile.GetImageData()->m_mem, imageSize);

	loadedTexture = bgfx::createTexture(data, BGFX_TEXTURE_SRGB, 0, textureInfo);

	return loadedTexture;

}

