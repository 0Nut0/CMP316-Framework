#include "SharedInterfaces/IEditor.h"
#include "EditorMainScene.h"
namespace Nutty 
{
	enum class Scene : int
	{
		Main
	};


	struct NuttyEditorSystem;
	//start of the editor layer of the engine. here is where initial engine core interfacing should happen to be passed onto the editor
	class NuttyEditorApp : public Nutty::INuttyEditor
	{
	public:
		NuttyEditorApp(Nutty::NuttyEditorSystem* _editorSystem);
		~NuttyEditorApp();

		void Init() override;
		void Shutdown() override;



	private:
		Nutty::NuttyEditorSystem* nutty_EditorSystem;
		NuttyEditorMainScene* mainScene;

	};
}