#include "IInput.h"
#include <vector>



namespace Nutty 
{
	//very basic input will make etter later
	class n_Input :	public IInput
	{
	public:
		n_Input();
		~n_Input();

		//checks against the currently pressed key passed by the window proc function
		bool IsKeyPressed(SDL_Keycode key) override;
		void setKey(SDL_Keycode key) override;
	private:
		SDL_Keycode key;

	};
}