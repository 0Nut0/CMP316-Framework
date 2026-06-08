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
		ImGuiContext* context = ImGui::CreateContext();
		ImGui::SetCurrentContext(context);
		ImGui::StyleColorsDark();

		io = &ImGui::GetIO();
		io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;


	}

	void NuttyImGui::NuttyGUIBegin(const char* _name)
	{
		ImGui::Begin(_name);
	}

	void NuttyImGui::NuttyGUIEnd()
	{
		ImGui::End();
	}

	void NuttyImGui::SetDisaplaySize(float _width, float _height)
	{
		windowWidth = _width;
		windowHeight = _height;
	}

	void NuttyImGui::ResizeGui()
	{
		io->DisplaySize.x = windowWidth;
		io->DisplaySize.y = windowHeight;
	}
	
	
	
}
