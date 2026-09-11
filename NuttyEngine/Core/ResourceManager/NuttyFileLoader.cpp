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
	fileData = nullptr;
}

Nutty::NuttyFileLoader::~NuttyFileLoader()
{
	delete alloc;
	delete fileReader;
}

void Nutty::NuttyFileLoader::LoadFile(bx::FilePath* _filePath)
{
	//using file reader interface, open the file, get the size and also populate a pointer to the image sata using bx::read()
	
	//clean up previously loaded data, makeref makes a copy of the data pointer so this is safe
	if (fileData != nullptr) 
	{
		delete fileData;
		fileData = nullptr;
	}

	fileSize = 0;
	bx::Error err;

	bx::open(opener, *_filePath, &err);
	fileSize = bx::getSize(opener);

	fileData = bx::alloc(alloc, fileSize);
	bx::read(opener, fileData, fileSize, &err);

	bx::close(opener);

}

const bgfx::Memory* Nutty::NuttyFileLoader::GetLoadedFile()
{
	//return bgfx allocated memory of the file as a copy
	return bgfx::copy(fileData, fileSize);
}
