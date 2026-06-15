#include "Input.h"
#include "SDL3/SDL_keyboard.h"
#include <iostream>
namespace Nutty 
{
	NuttyInput::NuttyInput(SDL_Window* _wHnd)
	{
		key = 0;
		window = _wHnd;
		
	
	}
	NuttyInput::~NuttyInput()
	{

	}
	bool NuttyInput::IsKeyPressed(uint32_t _key)
	{
		if (_key == key) 
		{
			key = 0;
			return true;
		}
		return false;
	}
	bool NuttyInput::IsKeyDown(uint32_t _key)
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
	

	void NuttyInput::setKey(uint32_t _key)
	{
		key = _key;
	}

	bool NuttyInput::WindowFocused()
	{
		return isFocused;
	}

	void NuttyInput::SetWindowFocused(bool _isFocused)
	{
		isFocused = _isFocused;
	}

	void NuttyInput::EnableRelativeMouseMode(bool _state)
	{
		SDL_SetWindowRelativeMouseMode(window,_state);
	}

	void NuttyInput::SetRelativeMousePositions(float x, float y)
	{
		rX = x;
		rY = y;
	}

	float NuttyInput::GetRelativeMousePositionX()
	{
		return rX;
	}

	float NuttyInput::GetRelativeMousePositionY()
	{
		return rY;
	}

	void NuttyInput::SetWindowDimensions(int _w, int _h)
	{
		windowWidth = _w;
		windowHeight = _h;
	}


	void NuttyInput::LockMouseToCentre()
	{
		SDL_WarpMouseInWindow(window, (float)windowWidth / 2.f, (float)windowHeight / 2.f);
			
		//sets mouse position to the centre of the screen
	}


}