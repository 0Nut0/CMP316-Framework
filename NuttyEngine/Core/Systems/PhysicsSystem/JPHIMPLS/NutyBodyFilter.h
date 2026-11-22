//#pragma once 
//#include "Jolt/Core/Core.h"
//#include "Jolt/Physics/Body/BodyFilter.h"
//#include "Jolt/Physics/Collision/ObjectLayer.h"
//namespace Nutty 
//{
//	//use to filter out bodies from current collision check. for example remove all players from collision check for
//	class NuttyBodyFilter : public JPH::BodyFilter
//	{
//	public :
//		NuttyBodyFilter() {};
//		bool ShouldCollide(const JPH::BodyID& _inBody) const override 
//		{
//			return true;
//		}
//
//		bool ShouldCollideLocked(const JPH::Body& _inBody) const override 
//		{
//			return true;
//		}
//
//
//	};
//
//
//	class NuttyObjectLayerFilter : public JPH::ObjectLayerFilter 
//	{
//	public:
//		NuttyObjectLayerFilter() {};
//
//		bool ShouldCollide(JPH::ObjectLayer _inLayer) const override 
//		{
//			return true; 
//		}
//	};
//
//}