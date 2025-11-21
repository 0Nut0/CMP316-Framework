
#pragma once

#include <vector>
namespace Nutty 
{
	//class BoxCollider3D;
	class RigidBody3D;
	class INuttyPhysics 
	{
	public:
		virtual ~INuttyPhysics() = default;
		virtual void Init() = 0;
		virtual void Shutdown() = 0;
		virtual void AddBody(RigidBody3D& _bod) = 0;
		virtual void RemoveBody(RigidBody3D& _bod) = 0;
		virtual void BatchAddBodies(std::vector<RigidBody3D>& _bodies) = 0;


	};
}