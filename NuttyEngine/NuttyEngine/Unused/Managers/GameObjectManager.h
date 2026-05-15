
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
		void Create(std::string _name) override;
		void Get(std::string _name) override;
		void CreatePlayer(std::string _name) override;
		void Update(float dt) override;

		void AddComponent();
		void GetComponent();



	private:
		GameObject* Player;
		ObjectPool<GameObject>* pool;
		std::map<std::string, GameObject*> allObjects;
	};
	

}