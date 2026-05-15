//#pragma once
//#include "DirectXMath.h"
//#include"d3d11.h"
//#include "WRL.h"
//#include "ICamera.h"
//#include "IInput.h"
//using namespace Microsoft::WRL;
//using namespace DirectX;
//
//namespace Nutty 
//{
//	class  Camera : public ICamera
//	{
//	public:
//		Camera(ID3D11Device* _device, ID3D11DeviceContext* _context, NuttyInput* _input,int width,int height);
//		~Camera();
//
//		void Init(float nearPlane, float farPlane, float fov, float aspect) override;
//
//		void HandleInput(float dt) override;
//		void Update(float dt) override;		
//
//
//		void SetPosition(DirectX::XMFLOAT3 _position) override;
//		void SetRotation(DirectX::XMFLOAT3 _rotation) override;
//		void SetMoveSpeed(float _speed) override;
//		void SetLookSensitivity(float _speed) override;
//
//
//		DirectX::XMMATRIX GetViewMat() override;
//		DirectX::XMMATRIX GetPerspectiveMat() override;
//		DirectX::XMFLOAT3 GetPosition()override;
//		DirectX::XMFLOAT3 GetRotation() override;
//		float GetMoveSpeed() override;
//		float GetLookSensitivity() override;
//
//
//	private:
//
//		DirectX::XMFLOAT3 position;
//		DirectX::XMFLOAT3 rotation;
//		DirectX::XMMATRIX viewMat;
//		DirectX::XMMATRIX perspectiveMat;
//		
//		DirectX::XMVECTOR lookAt;
//
//		DirectX::XMVECTOR forward;
//		DirectX::XMVECTOR RightVec;
//		DirectX::XMVECTOR up;
//
//		ComPtr<ID3D11Device> device;
//		ComPtr<ID3D11DeviceContext> context;
//
//		IInput* input;
//
//		float width;
//		float height;
//
//		float moveSpeed;
//		float lookSensitivity;
//		float newX = 0;
//		float newY = 0;
//		float oldX = 0;
//		float oldY = 0;
//	};
//}