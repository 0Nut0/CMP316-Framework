#pragma once

namespace Nutty 
{
	class INuttyResourceManager 
	{
	public:
		virtual void LoadTexture(wchar_t* _rID, wchar_t* _location)=0;
		virtual void LoadModel(wchar_t* _rID, wchar_t* _location)=0;
		virtual void GetTexture(wchar_t* _rID)=0;
		virtual void GetModel(wchar_t* _rID)=0;

		
	};
}