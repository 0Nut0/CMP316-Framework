#pragma once
namespace Nutty
{
	struct INuttyGui
	{
		virtual ~INuttyGui() = default;
		virtual void NuttyGUIBegin(const char* _windowName) = 0;
		virtual void NuttyGUIEnd() = 0;
	};
}