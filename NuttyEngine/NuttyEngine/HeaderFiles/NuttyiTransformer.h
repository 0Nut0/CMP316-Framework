#pragma once
#include "DirectXMath.h"

namespace Nutty 
{
	struct NuttyEntity;
	class NuttyITransformer 
	{
	public:
		virtual void Update(float _dt) = 0;
		virtual ~NuttyITransformer() = default;

	};
}