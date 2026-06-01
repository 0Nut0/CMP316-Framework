#pragma once
#include <typeinfo>
template <typename T>
class NuttyResource
{
public:
	NuttyResource()
	{

	};
	NuttyResource(T& _instance)
	{
		resource = _instance;
	};
	~NuttyResource()
	{
	};
	//remember to deref
	T* GetPtr() { return &resource; }
	uint64_t refCount() { return refs; }
	void StepUp() { refs++; }
	void StepDown() { refs--; }

private:
	T resource;
	uint64_t refs;
};	

//void operator =(T* _resource)
//{
//	if (init)
//	{
//		init = false;
//		return;
//	}

//	const std::type_info& info = typeid(_resource);
//	const std::type_info& this_info = typeid(this);

//	//here we make sure we arent attempting to assign a mesh to a material and vice versa

//	if ((info.name() == "NuttyMesh" && this_info.name() == "NuttyMaterial") || (info.name() == "NuttyMaterial" && this_info.name() == "NuttyMesh"))
//	{
//		return;
//	}

//	resource = _resource;
//	refs++;

//}