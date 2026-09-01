#include "TestGA.h"
#include "SharedInterfaces/NuttyIECS.h"

TestGA::TestGA(Nutty::INuttyECS* _ecs, const std::string& _name) : Nutty::NuttyGameObject(_ecs,_name)
{
	std::cout << "I Am Test GA Object : name : " << _name << std::endl;
}

TestGA::~TestGA()
{

}

void TestGA::Init()
{

}

void TestGA::OnUpdate(float _dt)
{

}

void TestGA::OnCollisionEnter(entt::entity _other)
{

}
