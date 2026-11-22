#pragma once

#include "Systems/Logger/LogMessageType.h"
#include <any>

namespace Nutty 
{


	class ILogger 
	{
		virtual void LogMessage() = 0;
		virtual void PrintMessage(const std::any& _message, LogMessageType _messageType) = 0;
	};
}