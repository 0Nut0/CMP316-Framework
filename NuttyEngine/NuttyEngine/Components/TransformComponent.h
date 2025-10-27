#pragma once
#include "Component.h"
#include "DirectXMath.h"
namespace Nutty 
{
	class TransformComponent : public Component
	{
	public:
		TransformComponent();
		~TransformComponent();
		void Init() override;
		void Update(float dt) override;
	private:
		//all private methods required by this component called by the above update similair to unity
		void GenerateMatrices();
	private:
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT3 rotation;
		DirectX::XMFLOAT3 scale;
	};
}