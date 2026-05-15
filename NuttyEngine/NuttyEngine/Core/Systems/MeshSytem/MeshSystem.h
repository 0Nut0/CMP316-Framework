
#pragma once
#include "PrivateInterfaces/NuttyIMesher.h"
#include "Components/MeshComponent.h"
#include "d3d11.h"
namespace objl 
{
	class Loader;
}
namespace Nutty
{
	
	//Mesh System 
	class NuttyMesher : public NuttyIMesher
	{
	public:
		NuttyMesher(ID3D11Device* _dev,ID3D11DeviceContext* _context);
		NuttyMesher();
		~NuttyMesher();

		void CreateMesh(entt::registry* _reg) override;
	private:
		void CreateModel(MeshComponent* _meshComp, std::string _location, bool _flipV);
		void CreateCube(MeshComponent* _comp);
		void CreateSphere(MeshComponent* _comp);
		void CreatePlane(MeshComponent* _comp);

		ID3D11Device* device;
		ID3D11DeviceContext* context;
		objl::Loader* loader;
	};
}