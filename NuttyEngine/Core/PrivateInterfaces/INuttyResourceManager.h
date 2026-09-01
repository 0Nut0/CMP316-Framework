#pragma once
#include <memory>
namespace Nutty 
{
	class TextureResource;
	class INuttyResourceManager 
	{
	public:
		virtual void LoadTexture2D(const char* _rID, const char* _location)=0;
		virtual void LoadModel(const char* _rID, const char* _location)=0;
		virtual void LoadPlane(const char* _rID, int _rows, int _columns) = 0;
		virtual std::shared_ptr<TextureResource> GetTexture(const char* _rID)=0;

		
	};
}