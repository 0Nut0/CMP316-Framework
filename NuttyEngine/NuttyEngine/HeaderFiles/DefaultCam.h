#pragma once
#include "DirectXMath.h"
#include"d3d11.h"
#include "WRL.h"
#include "ICamera.h"
using namespace Microsoft::WRL;
using namespace DirectX;

namespace Nutty 
{
	class  Camera : public ICamera
	{
	public:
		Camera(ID3D11Device* _device, ID3D11DeviceContext* _context);
		~Camera();

		void Init(float nearPlane, float farPlane, float fov, float aspect,float width,float height) override;

		void HandleInput() override;
		void Update(float dt) override;		

		DirectX::XMFLOAT3 GetPosition()override;
		void SetPosition(DirectX::XMFLOAT3 _position)override;

		DirectX::XMFLOAT3 GetRotation()override;
		void SetRotation(DirectX::XMFLOAT3 _rotation)override;

		DirectX::XMMATRIX GetViewMat();
		DirectX::XMMATRIX GetOrthoMat();



	private:

		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT3 rotation;
		DirectX::XMMATRIX viewMat;
		DirectX::XMMATRIX orthoMat;

		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> context;



	};
}