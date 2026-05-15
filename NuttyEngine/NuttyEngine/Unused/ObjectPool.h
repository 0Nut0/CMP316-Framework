#pragma once
//type varied object pool class 

//allocates a pool of memory using placement new operator.

//contains functions for interfacing with the pool such as creation and destruction

//destruction will tombstone an object instead of actuall deleting it, means we can recycle the object from the same address and make it a different one instead 

namespace Nutty 
{
	template<class T> class ObjectPool 
	{
	public : 
		ObjectPool(size_t instances)
		{
			//perform the allocation with placement new
			location = new char(sizeof(T) * instances);
		}
		
		~ObjectPool() 
		{
			//delete the pool when this pool is deleted
			delete location;
		}

		template<typename... Args>
		T* Create(Args&... args) 
		{
			//create object of type T in the pool and return a pointer to it
			T* ptr = new(location) T(args...);
			return ptr;
		}


	private:
		void* location;
		
	};
}