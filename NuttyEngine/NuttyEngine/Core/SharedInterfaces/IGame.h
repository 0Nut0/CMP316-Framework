#pragma once

class IGame 
{
public:
	virtual void Init() = 0;
	virtual ~IGame() = default;
};