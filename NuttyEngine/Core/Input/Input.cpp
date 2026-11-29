#include "Input.h"
#include "SDL3/SDL_keyboard.h"
#include <iostream>
namespace Nutty 
{
	Input::Input(SDL_Window* _wHnd)
	{
		key = 0;
		window = _wHnd;
		
	
	}
	Input::~Input()
	{

	}
	bool Input::IsKeyPressed(uint32_t _key)
	{
		if (_key == key) 
		{
			return true;
		}
		return false;
	}
	bool Input::IsKeyDown(uint32_t _key)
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
	

	void Input::setKey(uint32_t _key)
	{
		key = _key;
	}

	bool Input::WindowFocused()
	{
		return isFocused;
	}

	void Input::SetWindowFocused(bool _isFocused)
	{
		isFocused = _isFocused;
	}

	void Input::EnableRelativeMouseMode(bool _state)
	{
		SDL_SetWindowRelativeMouseMode(window,_state);
	}

	void Input::SetRelativeMousePositions(float x, float y)
	{
		rX = x;
		rY = y;
	}

	float Input::GetRelativeMousePositionX()
	{
		return rX;
	}

	float Input::GetRelativeMousePositionY()
	{
		return rY;
	}

	void Input::SetWindowDimensions(int _w, int _h)
	{
		windowWidth = _w;
		windowHeight = _h;
	}


	void Input::LockMouseToCentre()
	{
		SDL_WarpMouseInWindow(window, (float)windowWidth / 2.f, (float)windowHeight / 2.f);
			
		//sets mouse position to the centre of the screen
	}


}