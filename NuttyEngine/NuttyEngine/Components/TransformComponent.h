#pragma once
#include "Component.h"
#include "DirectXMath.h"
namespace Nutty 
{
	//class TransformComponent : public Component
	//{
	//public:

	//	TransformComponent();
	//	TransformComponent(GameObject* _parentObject);
	//	~TransformComponent();
	//	
	//	void Update(float dt) override;

	//	DirectX::XMMATRIX GetWorldMatrix();
	//private:
	//	//all private methods required by this component called by the above update similair to unity
	//	void GenerateWorldMatrix();
	//private:
	//	DirectX::XMFLOAT3 position;
	//	DirectX::XMFLOAT3 rotation;
	//	DirectX::XMFLOAT3 scale;

	//	DirectX::XMMATRIX world;

	//	GameObject* MyParent;
	//};


	struct TransformComponent 
	{
		//used for imGui
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT3 rotation;
		DirectX::XMFLOAT3 scale = {1.f,1.f,1.f};


		DirectX::XMMATRIX WorldMatrix;
		//used for instance data
	};
}
