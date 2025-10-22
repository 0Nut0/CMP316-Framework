#include "Input.h"
#include "SDL3/SDL_keyboard.h"
#include <iostream>
namespace Nutty 
{
	n_Input::n_Input()
	{
		key = 0;
	}
	n_Input::~n_Input()
	{
		IInput::~IInput();
	}
	bool n_Input::IsKeyPressed(uint32_t _key)
	{
		if (_key == key) 
		{
			key = 0;
			return true;
		}
		return false;
	}
	bool n_Input::IsKeyDown(uint32_t _key) 
	{

		//Get the current state of the Keyboard
		int numKeys;
		const bool* keyboard = SDL_GetKeyboardState(&numKeys);
		
		//check if that key is down
		bool keyDown = keyboard[key];

		//also check if its the key we are wanting
		if (keyDown && _key == key) 
		{
			return true;
		}
		
		return false;

	}
	

	void n_Input::setKey(uint32_t _key)
	{
		key = _key;
	}


}