#ifndef ILOGGER_HPP
#define ILOGGER_HPP

#include <string>
#include <memory>
#include <vector>

/** Log level enumeration */
enum class LogLevel
{
    DEBUG = 0,
    INFO,
    WARN,
    ERROR
};

/** Logger interface */
class ILogger
{
public:
    virtual ~ILogger() = default;

    virtual void log(LogLevel level,
                     const char* file,
                     int line,
                     const std::string& message) = 0;

    virtual void setLevel(LogLevel level) = 0;
};

/** Console logger implementation */
class ConsoleLogger : public ILogger
{
public:
    ConsoleLogger();

    void log(LogLevel level,
             const char* file,
             int line,
             const std::string& message) override;

    void setLevel(LogLevel level) override;

private:
    LogLevel currentLevel;
};

/** File logger implementation */
class FileLogger : public ILogger
{
public:
    explicit FileLogger(const std::string& filename);

    void log(LogLevel level,
             const char* file,
             int line,
             const std::string& message) override;

    void setLevel(LogLevel level) override;

private:
    std::string filename;
    LogLevel currentLevel;
};

/** Multi-logger implementation */
class MultiLogger : public ILogger
{
public:
    void addLogger(std::unique_ptr<ILogger> logger);

    void log(LogLevel level,
             const char* file,
             int line,
             const std::string& message) override;

    void setLevel(LogLevel level) override;

private:
    std::vector<std::unique_ptr<ILogger>> loggers;
};

/** Logger manager implementation */
class LoggerManager
{
public:
    static void init(std::unique_ptr<ILogger> logger);
    static ILogger& get();

private:
    static LoggerManager& instance();

    std::unique_ptr<ILogger> loggerInstance;
};

/** Logs a message */
void logMessage(LogLevel level,
                const char* file,
                int line,
                const char* fmt,
                ...);


/** Debug log macro */
#define LOG_DEBUG(...) do { logMessage(LogLevel::DEBUG, __FILE__, __LINE__, __VA_ARGS__); } while(0)
#define LOG_INFO(...)  do { logMessage(LogLevel::INFO,  __FILE__, __LINE__, __VA_ARGS__); } while(0)
#define LOG_WARN(...)  do { logMessage(LogLevel::WARN,  __FILE__, __LINE__, __VA_ARGS__); } while(0)
#define LOG_ERROR(...) do { logMessage(LogLevel::ERROR, __FILE__, __LINE__, __VA_ARGS__); } while(0)

#endif // ILOGGER_HPP