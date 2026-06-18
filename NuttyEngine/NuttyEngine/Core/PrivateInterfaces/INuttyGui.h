#pragma once
namespace Nutty
{
	struct INuttyGui
	{
		virtual ~INuttyGui() = default;
		virtual void NuttyGUIBegin(const char* _windowName) = 0;
		virtual void NuttyGUICreateText(const char* _text) = 0;
		virtual void NuttyGUICreateCheckbox(const char* _name,bool* _bool) = 0;
		virtual void NuttyGUICreateSliderFloat(const char* _name, float* _value, float _min, float _max) = 0;
		virtual void NuttyGUICreateSliderFloat2(const char* _name, float* _value, float _min, float _max) = 0;
		virtual void NuttyGUICreateSliderFloat3(const char* _name, float* _value, float _min, float _max) = 0;
		virtual void NuttyGUIShowPerformanceStats(bool _state) = 0;
		virtual void NuttyGUIEnd() = 0;
	};
}