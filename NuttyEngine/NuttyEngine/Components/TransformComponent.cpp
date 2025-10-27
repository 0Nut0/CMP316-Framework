#include "TransformComponent.h"
#include <typeinfo>
namespace Nutty 
{
	TransformComponent::TransformComponent()
	{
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
	}
	void TransformComponent::GenerateMatrices() 
	{
		//creates world matrix for this transform
	}
}