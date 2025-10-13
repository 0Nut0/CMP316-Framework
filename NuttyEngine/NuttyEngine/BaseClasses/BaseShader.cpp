#include "BaseShader.h"
#include "BaseShader.h"

namespace Nutty 
{
	
	ID3D10Blob BaseShader::GetBuffer()
	{
		return buffer.GetAddressOf();
	}


}

