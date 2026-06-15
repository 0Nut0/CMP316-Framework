#include "PrivateInterfaces/IInput.h"
#include <vector>
#include "SDL3/SDL.h"


namespace Nutty 
{
	//very basic input will make etter later
	class NuttyInput :	public NuttyIInput
	{
	public:
		NuttyInput(SDL_Window* _wHnd);
		~NuttyInput();

		//checks against the currently pressed key passed by the window proc function
		bool IsKeyPressed(uint32_t key) override;
		//reads the keyboard state every frame for the requested key being held down
		bool IsKeyDown(uint32_t key) override;
		void setKey(uint32_t key) override;
		
		bool WindowFocused()override;
		void SetWindowFocused(bool _isFocused) override;

		void EnableRelativeMouseMode(bool _state);

		void SetRelativeMousePositions(float x , float y)override;
		float GetRelativeMousePositionX()override;
		float GetRelativeMousePositionY()override;
		void SetWindowDimensions(int w, int h) override;
		void LockMouseToCentre() override;

	private:
		uint32_t key;
		bool isFocused;
		SDL_Window* window;
		

		//used for locking mouse position
		int windowHeight;
		int windowWidth;

		float rX=0;
		float rY=0;
	};
}