#include "ILogger.hpp"

#include <iostream>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cstdarg>
#include <vector>
#include <cstring>

/** Gets the local time */
#ifdef _WIN32
    #define LOCALTIME(tm, time) localtime_s(&(tm), &(time))
#else
    #define LOCALTIME(tm, time) localtime_r(&(time), &(tm))
#endif

static std::mutex logMutex;

/** Gets the current time as a string */
static std::string getCurrentTime()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
    LOCALTIME(tm, time);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

/** Converts a log level to a string representation */
static const char* levelToString(LogLevel level)
{
    switch (level)
    {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO";
        case LogLevel::WARN:  return "WARN";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

/** Gets the file name from a full path */
static const char* getFileName(const char* path)
{
    const char* slash1 = strrchr(path, '/');
    const char* slash2 = strrchr(path, '\\');

    const char* file = slash1 > slash2 ? slash1 : slash2;
    return file ? file + 1 : path;
}

/** Formats a string with the given format and arguments */
static std::string formatString(const char* fmt, va_list args)
{
    va_list argsCopy;
    va_copy(argsCopy, args);

    int size = vsnprintf(nullptr, 0, fmt, argsCopy);
    va_end(argsCopy);

    if (size <= 0)
        return "";

    std::vector<char> buffer(size + 1);
    vsnprintf(buffer.data(), buffer.size(), fmt, args);

    return std::string(buffer.data());
}

/** Constructor for ConsoleLogger */
ConsoleLogger::ConsoleLogger()
    : currentLevel(LogLevel::DEBUG)
{}

/** Sets the log level */
void ConsoleLogger::setLevel(LogLevel level)
{
    currentLevel = level;
}

/** Logs a message */
void ConsoleLogger::log(LogLevel level,
                        const char* file,
                        int line,
                        const std::string& msg)
{
    if (level < currentLevel)
        return;

    std::lock_guard<std::mutex> lock(logMutex);

    std::cout
        << "[" << getCurrentTime() << "] "
        << "[" << levelToString(level) << "] "
        << "[" << getFileName(file) << ":" << line << "] "
        << msg
        << std::endl;
}

/** Constructor for FileLogger */
FileLogger::FileLogger(const std::string& filename)
    : filename(filename), currentLevel(LogLevel::DEBUG)
{}

/** Sets the log level */
void FileLogger::setLevel(LogLevel level)
{
    currentLevel = level;
}

/** Logs a message */
void FileLogger::log(LogLevel level,
                     const char* file,
                     int line,
                     const std::string& msg)
{
    if (level < currentLevel)
        return;

    std::lock_guard<std::mutex> lock(logMutex);

    std::ofstream ofs(filename, std::ios::app);

    ofs
        << "[" << getCurrentTime() << "] "
        << "[" << levelToString(level) << "] "
        << "[" << getFileName(file) << ":" << line << "] "
        << msg
        << std::endl;
}

/** Adds a logger to the multi-logger */
void MultiLogger::addLogger(std::unique_ptr<ILogger> logger)
{
    loggers.push_back(std::move(logger));
}

/** Sets the log level for all loggers */
void MultiLogger::setLevel(LogLevel level)
{
    for (auto& l : loggers)
        l->setLevel(level);
}

/** Logs a message */
void MultiLogger::log(LogLevel level,
                      const char* file,
                      int line,
                      const std::string& msg)
{
    for (auto& l : loggers)
        l->log(level, file, line, msg);
}

/** Gets the singleton instance of the logger manager */
LoggerManager& LoggerManager::instance()
{
    static LoggerManager inst;
    return inst;
}

/** initializes the logger manager with a logger */
void LoggerManager::init(std::unique_ptr<ILogger> logger)
{
    instance().loggerInstance = std::move(logger);
}

/** Gets the logger instance */
ILogger& LoggerManager::get()
{
    if (!instance().loggerInstance)
    {
        static ConsoleLogger fallback;
        return fallback;
    }

    return *instance().loggerInstance;
}

/** Logs a message */
void logMessage(LogLevel level,
                const char* file,
                int line,
                const char* fmt,
                ...)
{
    va_list args;
    va_start(args, fmt);

    std::string msg = formatString(fmt, args);

    va_end(args);

    LoggerManager::get().log(level, file, line, msg);
}