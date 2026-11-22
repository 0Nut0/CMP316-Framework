#pragma once


namespace Nutty 
{
	enum class CollisionLayers : int
	{
		//define your own collision layers here. _END Must be defined at the end of the list

		PLAYER,
		GROUND,
		MOVING,
		NON_MOVING,
		WALL,
		_END
	};
}


