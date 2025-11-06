#pragma once
#include <string>
namespace Nutty 
{
	class GameObject;

	class IGameObject 
	{
	public:
		virtual void Create(std::string _name) = 0;
		virtual void Get(std::string _name) = 0;
		virtual void CreatePlayer(std::string _name) = 0;

		virtual void Update(float dt) = 0;

	};

}