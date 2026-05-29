#pragma once

template <typename T>
class NuttyResourcePointer
{
public:
	NuttyResourcePointer(bool _isPersistent)
	{
		init = true;
		resource = new T();
		base = resource;
		canBeDeleted = _isPersistent;

	};
	~NuttyResourcePointer()
	{
		delete base;
	};
	//remember to deref
	T* GetPtr() { return T };
	uint64_t refCount() { return refs; }

	void operator =(T* _resource)
	{
		if (init)
		{
			init = false;
			return;
		}

		std::type_info info = typeid(_resource);
		std::type_info this_info = typeid(this);

		//here we make sure we arent attempting to assign a mesh to a material and vice versa

		if ((info.name() == "NuttyMesh" && this_info.name() == "NuttyMaterial") || (info.name == "NuttyMaterial" && this_info.name == "NuttyMesh"))
		{
			return;
		}

		resource = _resource;
		refs++;

	}

	bool canBeDeleted;
private:
	T* resource;
	T* base;
	uint64_t refs;
	bool init;

};