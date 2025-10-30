
#include "GameObject.h"
#include "ObjectPool.h"
#include <vector>
#include "IGameObject.h"
namespace Nutty 
{
	//manages creation, deletion and updating of game objects and components
	class GameObjectManager : public IGameObject 
	{
	public:
		GameObjectManager(size_t instances);
		~GameObjectManager();
		void Create() override;
		void CreatePlayer() override;
		void Update(float dt) override;
	private:
		
		GameObject* Player;
		ObjectPool<GameObject>* pool;
		std::vector<GameObject*> allObjects;

	};
	
}