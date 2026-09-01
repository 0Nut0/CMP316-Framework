#include "GUI/NuttyImGui.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "imgui_impl_sdl3.h"
#include "SDL3/SDL.h"
#include "Systems/TransformSystem/TransformSystem.h"
namespace Nutty
{

	NuttyImGui::NuttyImGui(NuttyRendererBGFX* _renderer,NuttyTransformer* _transformer, SDL_Window* _window)
	{
		renderer = _renderer;
		window = _window;
		transformer = _transformer;

		buttonSize.x = 100.f;
		buttonSize.y = 100.f;
	}

	NuttyImGui::~NuttyImGui() 
	{
	
	}
	void NuttyImGui::Init() 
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

	void NuttyImGui::Shutdown() 
	{
		ImGui_ImplSDL3_Shutdown();
		ImGui::DestroyContext();
	}

	void NuttyImGui::NuttyGUIBegin(const char* _name)
	{
		ImGui::Begin(_name);
	}

	void NuttyImGui::NuttyGUICreateText(const char* _text)
	{
		ImGui::Text(_text);
	}

	bool NuttyImGui::NuttyGUICreateCheckbox(const char* _name ,bool* _bool)
	{
		return ImGui::Checkbox(_name, _bool);
	}

	void NuttyImGui::NuttyGUIShowPerformanceStats(bool _state)
	{
		renderer->SetDebug(_state);
	}

	bool NuttyImGui::NuttyGUICreateSliderFloat(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat(_name, _value, _min, _max);
	}

	bool NuttyImGui::NuttyGUICreateSliderFloat2(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat2(_name, _value, _min, _max);
	}

	bool NuttyImGui::NuttyGUICreateSliderFloat3(const char* _name, float* _value, float _min, float _max)
	{
		return ImGui::SliderFloat3(_name, _value, _min, _max);
	}

	bool NuttyImGui::NuttyGUICreateButton(const char* _name )
	{
		return ImGui::Button(_name, {buttonSize.x,buttonSize.y});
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
