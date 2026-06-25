#pragma once
#include "PrivateInterfaces/INuttyGui.h"
#include "imgui.h"
#include "glm/glm.hpp"

struct SDL_Window;
namespace Nutty 
{
	//abstracted imgui class to tie UI to a single system instance to be passed into the dll
	class NuttyRendererBGFX;
	class NuttyTransformer;
	
	class NuttyImGui : public INuttyGui 
	{
	public:
		NuttyImGui(NuttyRendererBGFX* _renderer, NuttyTransformer* _transformer, SDL_Window* _window);
		~NuttyImGui();

		void Init();//initialises imgui context and other params

		void Shutdown();

		//creates ImGui Window
		void NuttyGUIBegin(const char* _name) override;

		//creates imgui text inside of a valid window
		void NuttyGUICreateText(const char* _text) override;

		//create a checkbox 
		bool NuttyGUICreateCheckbox(const char* _name,bool* _bool) override;

		//toggles performance information
		void NuttyGUIShowPerformanceStats(bool _state) override;
	
		//create a slider. pass name and Ptr to floating point value
		bool NuttyGUICreateSliderFloat(const char* _name, float* _value, float _min, float _max) override;
		bool NuttyGUICreateSliderFloat2(const char* _name, float* _value, float _min, float _max) override;
		bool NuttyGUICreateSliderFloat3(const char* _name, float* _value, float _min, float _max) override;

		//buttons
		bool NuttyGUICreateButton(const char* _name) override;

		//Ends Imgui Window
		void NuttyGUIEnd() override;

		void SetDisaplaySize(float width, float height);
		void ResizeGui();

	private:

		int windowWidth;
		int windowHeight;
		SDL_Window* window;
		ImGuiIO* io;
		bool isEnabled;
		NuttyRendererBGFX* renderer;
		NuttyTransformer* transformer;
		ImGuiContext* context;

		glm::vec2 buttonSize;
	};
}