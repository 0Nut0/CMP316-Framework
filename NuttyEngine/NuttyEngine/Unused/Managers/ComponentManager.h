#pragma once
#include "ObjectPool.h"

#include "TransformComponent.h"


//Manages pools of components at runtime
class ComponentManager 
{
public:

	ComponentManager(size_t _instances);
	~ComponentManager();

	//template<typename CompType, typename... Args>
	//CompType* create(Args&... args) 
	//{
	//	//create component in the pool, forwarding the arguments for the components constructor
	//	return pool->Create(std::forward<CompType>(args));
	//}
	//

	

private:

	Nutty::ObjectPool<Nutty::Component*>* pool;
};