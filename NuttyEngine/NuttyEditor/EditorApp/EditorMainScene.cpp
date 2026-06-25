#include "EditorMainScene.h"
#include "SharedInterfaces/NuttyEditorSystem.h"
#include "Systems/ECS/ECS.h"
#include <iostream>
Nutty::NuttyEditorMainScene::NuttyEditorMainScene(NuttyEditorSystem* _editorSystem) : NuttyScene()
{
	editorSystem = _editorSystem;
	std::cout << "I am Editor" << std::endl;
}

Nutty::NuttyEditorMainScene::~NuttyEditorMainScene()
{
}

void Nutty::NuttyEditorMainScene::Init()
{

}

void Nutty::NuttyEditorMainScene::HandleInput(float _dt)
{
}

void Nutty::NuttyEditorMainScene::Update(float _dt)
{
}

void Nutty::NuttyEditorMainScene::Render()
{
	editorSystem->renderer->Render(editorSystem->ecs->Registry());
}

void Nutty::NuttyEditorMainScene::HandleGUI()
{
	editorSystem->renderer->BeginImGui();
	editorSystem->gui->NuttyGUIBegin("IM AN EDITOR");


	if(editorSystem->gui->NuttyGUICreateButton("SWAP TO GAME"))
	{
		editorSystem->engine->PrepareSwapContext(EngineState::GAME_STATE);
	}


	editorSystem->gui->NuttyGUIEnd();
}
