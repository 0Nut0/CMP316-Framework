#include "BaseShader.h"


namespace Nutty 
{
	class DefaultShader : public BaseShader
	{
	public:
		DefaultShader(ComPtr<ID3D11Device>& device, ComPtr<ID3D11DeviceContext>& context);
		void Init(std::wstring _vShader, std::wstring _pShader) override;
		void SetShaderParams();
		void render();



	private:
		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> context;
		ComPtr<ID3D11InputLayout> inputLayout;

		ComPtr<ID3D11Buffer> matrixBuffer;
		ComPtr<ID3D11Buffer> lightBuffer;
		ComPtr<ID3D11SamplerState> samplerState;

	};
}
