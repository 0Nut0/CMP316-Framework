#include "Logger.h"
#include "SDL3/SDL_log.h"
#include <string>
#include "Systems/TimeManager/TimeManager.h"

#include <condition_variable>


#include "SDL3/SDL.h"

bool Nutty::Logger::applicationEnded = false;

Nutty::Logger::Logger()
{
	/*aMessageIsReady = false;
	loggerThread = std::thread(&Logger::PushMessages,this);

	std::thread::id id = loggerThread.get_id();*/

	loggerThread = SDL_CreateThread(PushMessages, "LoggerThread", (void*)&messages);
	SDL_DetachThread(loggerThread);
}

Nutty::Logger::~Logger()
{

}

void Nutty::Logger::Init(Nutty::NuttyTimeManager* _time) 
{
	time = _time;

}

void Nutty::Logger::SetApplicationEnded(bool _state)
{
	applicationEnded = _state;
}

void Nutty::Logger::LogMessage()
{
}

void Nutty::Logger::PrintMessage(const std::any& _message, LogMessageType _messageType)
{
	//lock access to the messages vector

	const std::type_info& type = _message.type();
	std::string output = "";


	if (type == typeid(int)) 
	{
		output = std::to_string(*_message._Cast<int>());
	}
	else if(type == typeid(float))
	{
		output = std::to_string(*_message._Cast<float>());
	}
	else 
	{
		output = *_message._Cast<std::string>();
	}
	
	//format time into message
	//SDL_Time t;
	//time->GetRealTime(&t);

	//std::string timeString = std::to_string(t);

	//output + " | " + timeString;

	//deduce the message type and print it
	
	

	LoggerMessage message;
	message.message = output;
	message.messageType = _messageType;

	messages.push_back(message);





	
	
}


//let the thread work
void Nutty::Logger::StartMessageThread()
{
	//messagesAccess.notify_one();
}

//end the thread for the current frame (make it wait)
void Nutty::Logger::EndMessageThread()
{
	//std::unique_lock<std::mutex> lock(messagesLock);
	//if(messages.empty())
	//	aMessageIsReady = false;

}



int Nutty::Logger::PushMessages(void* data)
{
	//function given to thread to print all messages until theres none left

	//std::unique_lock<std::mutex> lock(messagesLock);

	//messagesAccess.wait(lock, [&] {return aMessageIsReady; });

		//messages.pop_back();
	//cast data to the vector 
	std::vector<LoggerMessage>* messageVec = static_cast<std::vector<LoggerMessage>*>(data);
	LoggerMessage message;


	while (!applicationEnded) 
	{
		if (messageVec->size() > 0)
		{
			message = messageVec->back();
			messageVec->pop_back();
		}
		switch (message.messageType)
		{
		case Nutty::LogMessageType::LOG_DEBUG:
			SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, message.message.c_str());
			break;
		case Nutty::LogMessageType::LOG_ERROR:
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, message.message.c_str());
			break;
		default:
			break;
		}
	}
	return 0;
}

Nutty::LoggerMessage Nutty::Logger::popMessage()
{
	return LoggerMessage();
}

size_t Nutty::Logger::messagesSize()
{
	return size_t();
}
