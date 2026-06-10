#include "NuttyFileLoader.h"

#include "bgfx/bgfx.h"
#include "bx/readerwriter.h"
#include "bx/file.h"
#include "bx/allocator.h"

Nutty::NuttyFileLoader::NuttyFileLoader()
{
	fileReader = new bx::FileReader();
	opener = fileReader;
	alloc = new bx::DefaultAllocator();
}

Nutty::NuttyFileLoader::~NuttyFileLoader()
{
}

void Nutty::NuttyFileLoader::LoadFile(bx::FilePath* _filePath)
{
	//using file reader interface, open the file, get the size and also populate a pointer to the image sata using bx::read()
	
	imageSize = 0;
	bx::Error err;

	bx::open(opener, *_filePath, &err);
	imageSize = bx::getSize(opener);

	imageData = bx::alloc(alloc, imageSize);
	bx::read(opener, imageData, imageSize, &err);

}

const bgfx::Memory* Nutty::NuttyFileLoader::GetLoadedFile()
{
	//return bgfx allocated memory of the loaded image
	return bgfx::makeRef(imageData, imageSize);
}
