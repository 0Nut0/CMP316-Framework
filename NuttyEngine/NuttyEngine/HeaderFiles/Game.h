#include "vector"
#include "IGame.h"
#include "IInput.h"
#include "DefaultCam.h"
#include <memory>
#include "Cube.h"
#include "IGameObject.h"
class ID3D11Renderer;
namespace Nutty
{
	enum CurrentScene
	{
		SCENE_1
	};
	class Game : public IGame  
	{
	public:
		
		Game(ID3D11Renderer* renderer, ICamera* iCam, Nutty::ICube* cube, Nutty::IInput* input, IGameObject* _gameObjInt);
		~Game();

		void HandleInput(float dt) override;
		void update(float dt) override;
		void init() override;
		

			

	

	private:
		//make container of scene objects and it can be indexed by the current scene
		ID3D11Renderer* rInterface;
		ICamera* cam;
		ICube* cube;
		IInput* input;
		IGameObject* GameObjInt;
	};
};