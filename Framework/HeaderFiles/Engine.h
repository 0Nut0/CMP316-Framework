#pragma once

namespace Engine 
{
	class EngineApp 
	{
	public:

		virtual void init();
		virtual void HandleInput();
		virtual void update();
		virtual void Render();


	private:
		//instances to system classes kept here

	};
}

