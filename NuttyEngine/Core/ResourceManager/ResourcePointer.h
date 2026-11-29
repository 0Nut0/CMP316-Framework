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

