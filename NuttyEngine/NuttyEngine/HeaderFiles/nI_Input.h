
//interface class for the input class to be passed to the game
#include "SDL3/SDL_events.h"
namespace Nutty
{

	class nI_Input 
	{
	public:
		virtual bool IsKeyPressed(SDL_Keycode key) = 0;
		virtual void setKey(SDL_Keycode key) = 0;
		virtual ~nI_Input() = default;

	};
}