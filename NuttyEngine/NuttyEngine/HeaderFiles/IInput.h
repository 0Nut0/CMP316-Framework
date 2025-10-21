#pragma once 
#include ""

namespace Nutty 
{
	class IInput 
	{
	public :

		virtual bool IsKeyPressed(SDL_Keycode key) = 0;
		virtual void setKey(SDL_Keycode key) = 0;
		virtual ~IInput() = default;
	};
}