#pragma once 
#include <stdint.h>

namespace Nutty 
{
	class NuttyIInput 
	{
	public :

		virtual bool IsKeyPressed(uint32_t key) = 0;
		virtual bool IsKeyDown(uint32_t key) = 0;
		virtual void setKey(uint32_t key) = 0;
		virtual bool WindowFocused() = 0;
		virtual void SetWindowFocused(bool _isFocused) = 0;
		virtual void LockMouseToCentre() = 0;
		virtual void SetWindowDimensions(int w , int h) = 0;
		virtual void SetRelativeMousePositions(float x, float y) = 0;
		virtual float GetRelativeMousePositionX() = 0;
		virtual float GetRelativeMousePositionY() = 0;
		virtual ~NuttyIInput() = default;
	};
}