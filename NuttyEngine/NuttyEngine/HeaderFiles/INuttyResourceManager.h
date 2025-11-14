#pragma once
#include <memory>
namespace Nutty 
{
	class TextureResource;
	class INuttyResourceManager 
	{
	public:
		virtual void LoadTexture2D(wchar_t* _rID, wchar_t* _location)=0;
		virtual void LoadModel(wchar_t* _rID, wchar_t* _location)=0;
		virtual std::shared_ptr<TextureResource> GetTexture(wchar_t* _rID)=0;

		
	};
}