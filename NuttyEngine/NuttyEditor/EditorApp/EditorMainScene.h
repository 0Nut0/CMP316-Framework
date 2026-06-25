
#pragma once 
#include "systems/SceneManager/Scene.h"
namespace Nutty
{
	struct NuttyEditorSystem;
	class NuttyEditorMainScene : public NuttyScene
	{
	public:
		NuttyEditorMainScene(NuttyEditorSystem* _editorSystem);
		~NuttyEditorMainScene();
		void Init() override;
		void HandleInput(float _dt) override;
		void Update(float _dt) override;
		void Render() override;
		void HandleGUI() override;
	private:
		NuttyEditorSystem* editorSystem;
		
	};
}

