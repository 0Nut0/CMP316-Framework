
#include "GameObject.h"
#include <NuttyEngine.cpp>
namespace Nutty 
{
	//performs the pooling of memory using a vector for GameObjects
	class GameObjectFactory 
	{
	public:
		GameObjectFactory(int instances);
		~GameObjectFactory();
		GameObject* create();
		void destroy();
	private:
		std::vector<GameObject*> GameObjects;
	};
	
}