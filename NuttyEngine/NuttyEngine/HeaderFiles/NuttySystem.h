

#include "NuttyRendererD3D11/ID3D11Renderer.h"
#include "NuttyICameraSystem.h"
#include "IInput.h"
#include "NuttyIMesher.h"
#include "NuttyISceneManager.h"
#include "NuttyITransformer.h"

namespace Nutty 
{
	class NuttyECS;
	struct NuttySystem
	{
		NuttyID3D11Renderer* nutty_IRenderer;
		NuttyICameraSystem* nutty_ICameraSystem;
		NuttyECS* nutty_ECS;
		NuttyIInput* nutty_IInput;
		NuttyIMesher* nutty_IMesher;
		NuttyISceneManager* nutty_SceneManager;
		NuttyITransformer* nutty_Transformer;
	};
}