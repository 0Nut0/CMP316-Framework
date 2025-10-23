#include "Input.h"
#include "SDL3/SDL_keyboard.h"
#include <iostream>
namespace Nutty 
{
	n_Input::n_Input(SDL_Window* _wHnd)
	{
		key = 0;
		window = _wHnd;
		
	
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
		bool keyDown = keyboard[_key];

		//also check if its the key we are wanting
		if (keyDown)
		{
			return true;
		}
		
		return false;

	}
	

	void n_Input::setKey(uint32_t _key)
	{
		key = _key;
	}

	bool n_Input::WindowFocused()
	{
		return isFocused;
	}

	void n_Input::SetWindowFocused(bool _isFocused)
	{
		isFocused = _isFocused;
	}

	void n_Input::SetRelativeMousePositions(float x, float y)
	{
		rX = x;
		rY = y;
	}

	float n_Input::GetRelativeMousePositionX()
	{
		return rX;
	}

	float n_Input::GetRelativeMousePositionY()
	{
		return rY;
	}

	void n_Input::GetWindowDimensions(int _w, int _h)
	{
		windowWidth = _w;
		windowHeight = _h;
	}


	void n_Input::LockMouseToCentre(bool _flag)
	{
		if (_flag) 
		{
			SDL_WarpMouseInWindow(window, (float)windowWidth / 2.f, (float)windowHeight / 2.f);
		}
		//sets mouse position to the centre of the screen

		


	}


}