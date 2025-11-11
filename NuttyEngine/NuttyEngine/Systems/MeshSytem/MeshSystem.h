
#pragma once
#include "NuttyIMesher.h"
#include "MeshComponent.h"
#include "d3d11.h"
namespace Nutty
{
	//Mesh System 
	class NuttyMesher : public NuttyIMesher
	{
	public:
		NuttyMesher(ID3D11Device* _dev,ID3D11DeviceContext* _context);
		~NuttyMesher();

		void CreateMesh(entt::registry* _reg) override;
		void CreateModel(entt::registry* _reg, wchar_t* _location);
	private:
		void CreateCube(MeshComponent* _comp);
		void CreateSphere(MeshComponent* _comp);
		void CreatePlane(MeshComponent* _comp);

		ID3D11Device* device;
		ID3D11DeviceContext* context;
	};
}