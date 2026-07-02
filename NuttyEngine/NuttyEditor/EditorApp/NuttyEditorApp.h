#include "SharedInterfaces/INuttyApp.h"
#include "EditorMainScene.h"
namespace Nutty 
{
	enum class Scene : int
	{
		Main
	};


	struct NuttyEditorSystem;
	//start of the editor layer of the engine. here is where initial engine core interfacing should happen to be passed onto the editor
	class NuttyEditorApp : public INuttyApp
	{
	public:
		NuttyEditorApp(Nutty::NuttyEditorSystem* _editorSystem);
		~NuttyEditorApp();

		void Init(entt::meta_ctx* _meta) override;
		void Shutdown() override;



	private:
		Nutty::NuttyEditorSystem* nutty_EditorSystem;
		NuttyEditorMainScene* mainScene;

	};
}