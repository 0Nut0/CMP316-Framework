#pragma once
#include <stdint.h>
namespace bx
{
	struct AllocatorI;
	struct FileReaderI;
	class FileReader;
	class FilePath;
}
namespace bgfx 
{
	struct Memory;
}

namespace Nutty 
{
	class FileLoader 
	{
	public:
		FileLoader();
		~FileLoader();
		
		

		void LoadFile(bx::FilePath* _filePath);
		const bgfx::Memory* GetLoadedFile();


	private:
		bx::AllocatorI* alloc;
		bx::FileReaderI* opener;
		bx::FileReader* fileReader;
		uint32_t fileSize;
		void* fileData;
		
	};
}