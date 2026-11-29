#include "GUI/NuttyImGui.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "imgui_impl_sdl3.h"
#include "SDL3/SDL.h"
#include "Systems/TransformSystem/TransformSystem.h"
namespace Nutty
{

	GUI::GUI(RendererBGFX* _renderer,NuttyTransformer* _transformer, SDL_Window* _window)
	{
		renderer = _renderer;
		window = _window;
		transformer = _transformer;

		buttonSize.x = 100.f;
		buttonSize.y = 100.f;
	}

	GUI::~GUI() 
	{
	
	}
	void GUI::Init() 
	{
		//https://github.com/ocornut/imgui/wiki/Getting-Started
		IMGUI_CHECKVERSION();
		context = ImGui::CreateContext();
		ImGui::SetCurrentContext(context);
		ImGui::StyleColorsDark();

		io = &ImGui::GetIO();
		io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

		ResizeGui();

		ImGui_ImplSDL3_InitForD3D(window);

	}

	void GUI::Shutdown() 
	{
		ImGui_ImplSDL3_Shutdown();
		ImGui::DestroyContext();
	}

	void GUI::NuttyGUIBegin(const char* _name)
	{
		ImGui::Begin(_name);
	}

	void GUI::NuttyGUICreateText(const char* _text)
	{
		ImGui::Text(_text);
	}

	bool GUI::NuttyGUICreateCheckbox(const char* _name ,bool* _bool)
	{
		return ImGui::Checkbox(_name, _bool);
	}

	void GUI::NuttyGUIShowPerformanceStats(bool _state)
	{
		renderer->SetDebug(_state);
	}

	bool GUI::NuttyGUICreateSliderFloat(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat(_name, _value, _min, _max);
	}

	bool GUI::NuttyGUICreateSliderFloat2(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat2(_name, _value, _min, _max);
	}

	bool GUI::NuttyGUICreateSliderFloat3(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat3(_name, _value, _min, _max);
	}

	bool GUI::NuttyGUICreateButton(const char* _name )
	{
		return ImGui::Button(_name, {buttonSize.x,buttonSize.y});
	}

	void GUI::NuttyGUIEnd()
	{
		ImGui::End();
	}

	void GUI::SetDisaplaySize(float _width, float _height)
	{
		windowWidth = _width;
		windowHeight = _height;
	}

	void GUI::ResizeGui()
	{
		io->DisplaySize.x = windowWidth;
		io->DisplaySize.y = windowHeight;
	}
	
	
	
}
