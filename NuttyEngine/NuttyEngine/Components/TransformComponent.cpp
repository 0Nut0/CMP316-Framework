#include "TransformComponent.h"
#include <typeinfo>
#include <iostream>
namespace Nutty 
{
	//TransformComponent::TransformComponent()
	//{
	//	
	//}
	//TransformComponent::TransformComponent(GameObject* _parentObject)
	//{
	//	std::cout << "I am a transform component" << std::endl;
	//	position = { 0.f,0.f,0.f };
	//	rotation = { 0.f,0.f,0.f };
	//	scale = { 1.f,1.f,1.f };
	//}
	//TransformComponent::~TransformComponent()
	//{

	//}

	//void TransformComponent::Update(float dt) 
	//{
	//	//calls any private methods to the component, called by the game
	//	GenerateWorldMatrix();

	//}
	//DirectX::XMMATRIX TransformComponent::GetWorldMatrix()
	//{
	//	return world;
	//}
	//void TransformComponent::GenerateWorldMatrix() 
	//{
	//	//creates world matrix for this transform
	//	
	//	DirectX::XMMATRIX Translation;
	//	DirectX::XMMATRIX RotationX;
	//	DirectX::XMMATRIX RotationY;
	//	DirectX::XMMATRIX RotationZ;
	//	DirectX::XMMATRIX Rotation;
	//	DirectX::XMMATRIX Scale;

	//	Translation = DirectX::XMMatrixTranslation(position.x, position.y, position.z);
	//	RotationX = DirectX::XMMatrixRotationX(rotation.x);
	//	RotationY = DirectX::XMMatrixRotationX(rotation.y);
	//	RotationZ = DirectX::XMMatrixRotationX(rotation.z);
	//	
	//	Rotation = RotationX * RotationY * RotationZ;

	//	Scale = DirectX::XMMatrixScaling(scale.x, scale.y, scale.z);

	//	world = Translation * Rotation * Scale;



	//}
}