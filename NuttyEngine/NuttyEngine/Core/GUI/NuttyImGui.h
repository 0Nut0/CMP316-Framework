#pragma once
#include "PrivateInterfaces/INuttyGui.h"
#include "imgui.h"

namespace Nutty 
{
	//abstracted imgui class to tie UI to a single system instance to be passed into the dll
	class NuttyRendererBGFX;
	class NuttyImGui : public INuttyGui 
	{
	public:
		NuttyImGui(NuttyRendererBGFX* _renderer);
		~NuttyImGui();

		void Init();//initialises imgui context and other params

		//creates ImGui Window
		void NuttyGUIBegin(const char* _name) override;

		//Ends Imgui Window
		void NuttyGUIEnd() override;

		void SetDisaplaySize(float width, float height);
		void ResizeGui();

	private:

		int windowWidth;
		int windowHeight;

		ImGuiIO* io;
		bool isEnabled;
		NuttyRendererBGFX* renderer;
	};
}