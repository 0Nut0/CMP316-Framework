#include "NuttyTextureLoader.h"
#include "bgfx/bgfx.h"
//#include "bx/bx.h"
//#include "bx.inl"
#include "bx/readerwriter.h"
#include "bx/file.h"
#include "bx/allocator.h"

Nutty::NuttyTextureLoader::NuttyTextureLoader()
{
	fileReader = new bx::FileReader();
	opener = fileReader;
	alloc = new bx::DefaultAllocator();
}

Nutty::NuttyTextureLoader::~NuttyTextureLoader()
{

}



bgfx::TextureHandle Nutty::NuttyTextureLoader::LoadTexture(const char* _fileLocation, int textureWidth, int textureHeight)
{
	if (_fileLocation[0] == '\0')
	{
		return bgfx::TextureHandle();
	}

	bgfx::TextureHandle loadedTexture;
	bgfx::TextureFormat textureFormat;
	bgfx::TextureInfo* textureInfo = nullptr;


	std::string fullPath = "Assets/" + (std::string)_fileLocation;

	bx::FilePath filepath;
	filepath.set(fullPath.c_str());



	uint32_t imageSize = 0;
	bx::Error err;
	
	//using file reader interface, open the file, get the size and also populate a pointer to the image sata using bx::read()
	bx::open(opener, filepath, &err);
	imageSize = bx::getSize(opener);

	void* imageData = bx::alloc(alloc, imageSize);
	bx::read(opener,imageData,imageSize,&err);

	const bgfx::Memory* imageDataMem = bgfx::makeRef(imageData,imageSize);

	loadedTexture = bgfx::createTexture(imageDataMem,BGFX_TEXTURE_NONE | BGFX_SAMPLER_NONE, 0, textureInfo);

	return loadedTexture;

}

