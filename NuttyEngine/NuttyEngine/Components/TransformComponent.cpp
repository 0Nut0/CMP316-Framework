#include "TransformComponent.h"
#include <typeinfo>
namespace Nutty 
{
	TransformComponent::TransformComponent()
	{
		position = { 0.f,0.f,0.f };
		rotation = { 0.f,0.f,0.f };
		scale = { 1.f,1.f,1.f };
	}
	TransformComponent::~TransformComponent()
	{
	}
	void TransformComponent::Init()
	{
	}
	void TransformComponent::Update(float dt) 
	{
		//calls any private methods to the omponent, called by the game
		GenerateMatrices();

	}
	void TransformComponent::GenerateMatrices() 
	{
		//creates world matrix for this transform
		
	}
}