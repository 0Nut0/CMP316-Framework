#include "vector"
#include "IGame.h"
#include "DefaultCam.h"
#include <memory>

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
		
		Game(ID3D11Renderer* rInterface);
		~Game();


		void update(float dt) override;
		void init() override;
		

				

	

	private:
		//make container of scene objects and it can be indexed by the current scene
		ID3D11Renderer* rInterface;
		std::unique_ptr<Camera> cam;
	};
};