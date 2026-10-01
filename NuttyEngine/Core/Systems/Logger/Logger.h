#pragma once
#include "SharedInterfaces/ILogger.h"
#include <vector>
#include <string>
#include "Systems/Logger/LoggerMessage.h"

#include "SDL3/SDL_thread.h"

namespace Nutty 
{
	class NuttyTimeManager;

	class Logger : public ILogger
	{
	public:

		Logger();
		~Logger();

		void Init(NuttyTimeManager* _time);

		void SetApplicationEnded(bool _state);

		//write to file
		void LogMessage() override;

		//wrtie to console
		void PrintMessage(const std::any& _message, LogMessageType _messageType) override;

		void StartMessageThread();
		void EndMessageThread();
	private:
		static int PushMessages(void* _data);
		LoggerMessage popMessage();
		size_t messagesSize();

		SDL_Thread* loggerThread;

		std::vector<LoggerMessage> messages;
	
		static bool applicationEnded;

		Nutty::NuttyTimeManager* time;
	};
}