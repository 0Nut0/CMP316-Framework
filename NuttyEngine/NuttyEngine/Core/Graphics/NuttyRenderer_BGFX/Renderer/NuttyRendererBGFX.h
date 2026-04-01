#include "Graphics/NuttyRendererD3D11/ID3D11Renderer.h"
#include "bgfx/bgfx.h"
namespace Nutty 
{
	class NuttyRendererBGFX : public NuttyID3D11Renderer 
	{
	public:

		NuttyRendererBGFX();
		~NuttyRendererBGFX();

		void Init();
		void Shutdown();

		void Render(entt::registry* _reg) override;


	private:
		
	};
}