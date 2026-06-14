#pragma once
namespace Nutty
{
	struct INuttyGui
	{
		virtual ~INuttyGui() = default;
		virtual void NuttyGUIBegin(const char* _windowName) = 0;
		virtual void NuttyGUICreateText(const char* _text) = 0;
		virtual void NuttyGUICreateCheckbox(const char* _name,bool* _bool) = 0;
		virtual void NuttyGUIShowPerformanceStats(bool _state) = 0;
		virtual void NuttyGUIEnd() = 0;
	};
}