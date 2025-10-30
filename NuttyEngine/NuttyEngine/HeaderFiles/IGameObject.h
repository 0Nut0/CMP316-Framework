#pragma once

class IGameObject 
{
public:
	virtual void Create() = 0;
	virtual void CreatePlayer() = 0;

	virtual void Update(float dt) = 0;

};