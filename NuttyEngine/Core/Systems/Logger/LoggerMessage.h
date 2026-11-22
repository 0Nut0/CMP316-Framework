#pragma once

namespace Nutty 
{
	enum class LogMessageType;
	struct LoggerMessage 
	{
		std::string message;
		LogMessageType messageType;
	};
}