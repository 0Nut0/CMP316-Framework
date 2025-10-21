#include "vector"
#include "IGame.h"
#include "IInput.h"
#include "DefaultCam.h"
#include <memory>
#include "Cube.h"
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
		
		Game(ID3D11Renderer* _rInterface,ICamera* _iCam, ICube* cube ,IInput* _input);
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

	
	};
};