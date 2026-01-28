#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <map>
#include <set>

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3
};

class Logger {
public:
    // Get logger instance for a specific class
    static Logger& getLogger(const std::string& className);
    
    // Configure log levels for a class
    static void configureClassLogLevel(const std::string& className, const std::set<LogLevel>& levels);
    
    // Set log file path
    static void setLogFile(const std::string& filePath);
    
    // Log methods
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    
    // Close log file
    static void close();

private:
    Logger(const std::string& className);
    ~Logger();
    
    void log(LogLevel level, const std::string& message);
    std::string levelToString(LogLevel level);
    bool shouldLog(LogLevel level);
    
    std::string m_className;
    static std::map<std::string, std::set<LogLevel>> s_classLogLevels;
    static std::string s_logFilePath;
    static std::ofstream s_logFile;
    static std::mutex s_logMutex;
    static std::map<std::string, std::shared_ptr<Logger>> s_loggers;
};

#endif // LOGGER_H
