#pragma once
#include "INuttyResourceManager.h"
namespace Nutty 
{
	class ResourceManager : public INuttyResourceManager 
	{
	public:
		void LoadTexture(wchar_t* _rID, wchar_t* _location) override;
		void LoadModel(wchar_t* _rID, wchar_t* _location) override;
		void GetTexture(wchar_t* _rID) override;
		void GetModel(wchar_t* _rID) override;

	private:
		void ReleaseResources();

		//make obj loader live here and the d3d11 device and device cont
	};
}