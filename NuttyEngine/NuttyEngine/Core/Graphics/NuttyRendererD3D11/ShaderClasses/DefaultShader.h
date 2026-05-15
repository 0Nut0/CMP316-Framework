#include "Graphics/NuttyRendererD3D11/BaseShader.h"
#include "Graphics/NuttyRendererD3D11/InstanceData.h"
#include "Components/MeshComponent.h"

namespace Nutty 
{
	
	class DefaultShader : public BaseShader
	{
	public:
		DefaultShader(ID3D11Device* device, ID3D11DeviceContext* context, std::wstring _vShader, std::wstring _pShader);
		void Init() override;
		void SetShaderParams(DirectX::XMMATRIX _world, DirectX::XMMATRIX _view, DirectX::XMMATRIX _projection, Light* _lightComponent, Material* _mat);
		void sendMeshData(Mesh* _data);
		void render(int indexCount);


	private:
		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> Context;
		ComPtr<ID3D11DeviceContext> context;
		ComPtr<ID3D11InputLayout> inputLayout;

		ComPtr<ID3D11Buffer> matrixBuffer;
		ComPtr<ID3D11Buffer> lightBuffer;
		ComPtr<ID3D11SamplerState> samplerState;

	};
}
