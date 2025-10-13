#include "BaseShader.h"


namespace Nutty 
{
	class DefaultShader : public BaseShader
	{
	public:
		DefaultShader(ComPtr<ID3D11Device>& device, ComPtr<ID3D11DeviceContext>& context);
		void Init(ComPtr<ID3D10Device>& device, std::wstring shaderPath) override;
		void SetShaderParams();
		void render();

	private:
		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> context;
	};
}
