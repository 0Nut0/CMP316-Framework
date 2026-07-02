#include "NuttyEditorApp.h"
#include "SharedInterfaces/NuttyEditorSystem.h"
#include "Systems/SceneManager/SceneManager.h"
Nutty::NuttyEditorApp::NuttyEditorApp(Nutty::NuttyEditorSystem* _editorSystem)
{
	nutty_EditorSystem = _editorSystem;
}

Nutty::NuttyEditorApp::~NuttyEditorApp()
{
}

void Nutty::NuttyEditorApp::Init()
{
	mainScene = new NuttyEditorMainScene(nutty_EditorSystem);
	nutty_EditorSystem->sceneManager->RegisterScene(mainScene);

}

void Nutty::NuttyEditorApp::Shutdown()
{
	
}

extern "C" __declspec(dllexport) Nutty::NuttyEditorApp* createEditor(Nutty::NuttyEditorSystem* _nutty_System)
{
	return new Nutty::NuttyEditorApp(_nutty_System);
}
//delete the Game in the DLL's heap
extern "C" __declspec(dllexport) void destroyEditor(Nutty::NuttyEditorApp* _editor)
{
	delete _editor;
}
