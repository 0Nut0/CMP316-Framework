#include "Input.h"
namespace Nutty 
{
	n_Input::n_Input()
	{

	}
	n_Input::~n_Input()
	{
		nI_Input::~nI_Input();
	}
	bool n_Input::IsKeyPressed(SDL_Keycode _key)
	{
		if (_key = key) 
		{
			return true;
		}
		return false;
	}
	
	

	void n_Input::setKey(SDL_Keycode _key)
	{
		key = _key;
	}


}