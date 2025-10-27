#include "GameObjectFactory.h"

Nutty::GameObjectFactory::GameObjectFactory(int instances)
{
	//pools the memory for the number of instances
	GameObjects.resize(instances);


}

Nutty::GameObjectFactory::~GameObjectFactory()
{
	//destroys the factory and the pooled memory
	
}

void Nutty::GameObjectFactory::create()
{

}
