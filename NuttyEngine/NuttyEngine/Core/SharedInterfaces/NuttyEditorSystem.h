#pragma once
//unlike the game this should refer to thwe actua lconcrete versions of each system to maximise functionality for the editor
namespace Nutty
{
	class NuttyECS;
	//struct INuttyGui;
	struct NuttyEditorSystem
	{
		NuttyECS* ecs;
	};
}