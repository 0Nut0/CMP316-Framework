#include "INuttyGui.h"
#include "imgui.h"

namespace Nutty 
{
	class NuttyImGui : public INuttyGui 
	{
	public:
		NuttyImGui();
		~NuttyImGui();

		void Init() override;
		void Shutdown() override;

		void HandleInput() override;
		void Update(float _dt) override;
		void RenderGUI() override;

	private:

	};
}