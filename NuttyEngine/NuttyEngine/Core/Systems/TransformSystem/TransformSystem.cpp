#include "TransformSystem.h"
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"

Nutty::NuttyTransformer::NuttyTransformer(NuttyECS* _ecs)
{
	ecs = _ecs;
}

Nutty::NuttyTransformer::~NuttyTransformer()
{
}

void Nutty::NuttyTransformer::UpdateLocalTransform(NuttyEntity _entity)
{

	XMVECTOR wX = { 1,0,0,0 };
	XMVECTOR wY = { 0,1,0,0 };
	XMVECTOR wZ = { 0,0,1,0 };

	XMVECTOR localRight = { 1,0,0,0 };
	XMVECTOR localUp = {0,1,0,0};
	XMVECTOR localForward = {0,0,1,0};
	
	XMVECTOR Pitch;
	XMVECTOR Yaw;
	XMVECTOR Roll;

	//set the local rotation quaternion of the object based on the imgui or current float3 transform
	//Nutty::TransformComponent* t = ecs->GetComponent<Nutty::TransformComponent>(_entity);

	/*if (!t)
		return;*/
	
	//calculate the local axes of the shape using its rotation floats against the globals

	//calc local x axis
	
	//use initial rotation of the y to properly orient the x and z

		

	//localUp = XMVector3Rotate(wY, t->rotationQuat);

	//Yaw = DirectX::XMQuaternionRotationAxis(localUp, t->rotation.y);

	//localRight = XMVector3Rotate(wX, t->rotationQuat);
	//Pitch = DirectX::XMQuaternionRotationAxis(localRight, t->rotation.x);


	//localForward = XMVector3Rotate(wZ, t->rotationQuat);
	//Roll = DirectX::XMQuaternionRotationAxis(wZ, t->rotation.z);

	//XMVECTOR YPR = Yaw * Pitch * Roll;

	//t->rotationQuat = XMQuaternionNormalize(XMVectorMultiply(t->rotationQuat, YPR));





}



void Nutty::NuttyTransformer::Update(float _dt)
{
	
	//loop over all transform components, grab their local quat rotation
	
	
	//and update it against the local using a quaternion built of rotation values


	entt::registry* reg = ecs->Registry();

	auto view = reg->view<Nutty::NuttyEntity>();

	for (auto it : view) 
	{
		Nutty::NuttyEntity ent = view.get<Nutty::NuttyEntity>(it);

		UpdateLocalTransform(ent);

		
	}
	

	
	

}
