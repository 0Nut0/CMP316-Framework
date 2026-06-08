#include "GUI/NuttyImGui.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
namespace Nutty
{

	NuttyImGui::NuttyImGui(NuttyRendererBGFX* _renderer)
	{
		renderer = _renderer;
	}

	NuttyImGui::~NuttyImGui() 
	{
	
	}
	void NuttyImGui::Init() 
	{
		//https://github.com/ocornut/imgui/wiki/Getting-Started
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGui::StyleColorsDark();

		io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;



	}

	void NuttyImGui::NuttyGUIBegin(const char* _name)
	{
		ImGui::Begin(_name);
	}

	void NuttyImGui::NuttyGUIEnd()
	{
		ImGui::End();
	}

	void NuttyImGui::SetDisaplaySize(int _width, int _height)
	{
		windowWidth = width;
		windowHeight = height;
	}

	void NuttyImGui::ResizeWindow()
	{
		io->DisplaySize.x = width;
		io->DisplaySize.y = height;
	}
	
	
	
}
