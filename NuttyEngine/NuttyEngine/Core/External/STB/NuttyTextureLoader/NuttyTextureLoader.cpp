#include "NuttyTextureLoader.h"
#include "bimg/bimg.h"

Nutty::NuttyTextureLoader::NuttyTextureLoader()
{
}

Nutty::NuttyTextureLoader::~NuttyTextureLoader()
{

}



bgfx::TextureHandle Nutty::NuttyTextureLoader::LoadTexture(const char* _fileLocation, int textureWidth, int textureHeight)
{
	bgfx::TextureHandle loadedTexture;
	bgfx::TextureFormat textureFormat;
	bgfx::TextureInfo* textureInfo = nullptr;

	std::string filepath = "Assets/" + (std::string)_fileLocation;

	if (_fileLocation == "" || _fileLocation == " ")
	{
		return bgfx::TextureHandle();
	}



	/*tinyddsloader::DDSFile ddsFile;
	ddsFile.Load(filepath.c_str());*/
	
	uint32_t imageSize = 0;

	const bgfx::Memory* data = bgfx::alloc(imageSize);

	memcpy(data->data, ddsFile.GetImageData()->m_mem, imageSize);

	loadedTexture = bgfx::createTexture(data,BGFX_TEXTURE_NONE | BGFX_SAMPLER_NONE, 0, textureInfo);

	return loadedTexture;

}

