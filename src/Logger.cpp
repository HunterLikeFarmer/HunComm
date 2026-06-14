#include <iostream>

#include "Logger.h"
#include "Timestamp.h"

Logger& Logger::instance()
{
    static Logger logger;
    return logger;
}

void Logger::setLogLevel(int level)
{
    logLevel_ = level;
}

void Logger::log(const std::string& message)
{
    std::string levelStr;
    switch (logLevel_)
    {
        case INFO:
            levelStr = "INFO";
            break;
        case ERROR:
            levelStr = "ERROR";
            break;
        case FATAL:
            levelStr = "FATAL";
            break;
        case DEBUG:
            levelStr = "DEBUG";
            break;
        default:
            levelStr = "UNKNOWN";
    }
    std::cout << "[" << Timestamp::now().toString() << "] [" << levelStr << "] " << message << std::endl;
}