#include "D3D11Renderer.h"
#include <iostream>


Nutty::D3D11Renderer::D3D11Renderer()
{
	std::cout << "I am Alive" << std::endl;
}

Nutty::D3D11Renderer::~D3D11Renderer()
{

}

void Nutty::D3D11Renderer::func()
{
	std::cout << "i am a non static object" << std::endl;
}
