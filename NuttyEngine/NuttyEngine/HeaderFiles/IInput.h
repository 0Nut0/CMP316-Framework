#pragma once 
#include <stdint.h>
namespace Nutty 
{
	class IInput 
	{
	public :

		virtual bool IsKeyPressed(uint32_t key) = 0;
		virtual bool IsKeyDown(uint32_t key) = 0;
		virtual void setKey(uint32_t key) = 0;
		virtual ~IInput() = default;
	};
}