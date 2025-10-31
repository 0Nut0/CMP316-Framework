#pragma once
#include <string>
namespace Nutty 
{
	class GameObject;

	class IGameObject 
	{
	public:
		virtual GameObject* Create(std::string _name) = 0;
		virtual GameObject* Get(std::string _name) = 0;
		virtual void CreatePlayer() = 0;

		virtual void Update(float dt) = 0;

	};

}