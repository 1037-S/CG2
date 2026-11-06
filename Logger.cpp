#include "Logger.h"

void Logger::Log(const string& message)
{
	OutputDebugStringA(message.c_str());

}
void Logger::Log(const wstring& message)
{
	Log(StringUtility::ConvertString(message));
}

void Logger::Log(ostream& os, const string& message)
{
	os << message << std::endl;
	OutputDebugStringA(message.c_str());
}
