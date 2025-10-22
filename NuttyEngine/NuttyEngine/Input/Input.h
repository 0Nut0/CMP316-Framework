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
		bool IsKeyPressed(uint32_t key) override;
		//reads the keyboard state every frame for the requested key being held down
		bool IsKeyDown(uint32_t key) override;
		void setKey(uint32_t key) override;
	private:
		uint32_t key;

	};
}