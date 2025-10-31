
#include "GameObject.h"
#include "ObjectPool.h"
#include <vector>
#include "IGameObject.h"
#include <string>
namespace Nutty 
{
	//manages creation, deletion and updating of game objects and components
	class GameObjectManager : public IGameObject 
	{
	public:
		GameObjectManager(size_t instances);
		~GameObjectManager();
		GameObject* Create(std::string _name) override;
		GameObject* Get(std::string _name) override;
		void CreatePlayer() override;
		void Update(float dt) override;




	private:
		GameObject* Player;
		ObjectPool<GameObject>* pool;
		std::map<std::string, GameObject*> allObjects;
	};
	
}