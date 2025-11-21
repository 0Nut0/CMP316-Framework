


namespace Nutty 
{
	enum BodyType 
	{
		BOX,
		SPHERE,
		
	};

	//struct to describe bounding box of an object. the jolt body is created by the half extent of this
	struct BoxCollider3D 
	{
		//bottom 4
		float v1;
		float v2;
		float v3;
		float v4;

		//top 4
		float v5;
		float v6;
		float v7;
		float v7;
	};

	//Describes all parameters needed for a jolt body
	struct RigidBody3D 
	{
		float mass;
		bool isTrigger;
		
	
	};
}