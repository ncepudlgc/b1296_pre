#include "Logger.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>

std::map<std::string, std::set<LogLevel>> Logger::s_classLogLevels;
std::string Logger::s_logFilePath = "twelvedata_client.log";
std::ofstream Logger::s_logFile;
std::mutex Logger::s_logMutex;
std::map<std::string, std::shared_ptr<Logger>> Logger::s_loggers;

Logger::Logger(const std::string& className) : m_className(className) {
    // Initialize log file if not already open
    std::lock_guard<std::mutex> lock(s_logMutex);
    if (!s_logFile.is_open() && !s_logFilePath.empty()) {
        s_logFile.open(s_logFilePath, std::ios::app);
    }
}

Logger::~Logger() {
    // Logger instances are managed by shared_ptr, so we don't close the file here
}

Logger& Logger::getLogger(const std::string& className) {
    std::lock_guard<std::mutex> lock(s_logMutex);
    auto it = s_loggers.find(className);
    if (it == s_loggers.end()) {
        s_loggers[className] = std::shared_ptr<Logger>(new Logger(className));
        return *s_loggers[className];
    }
    return *it->second;
}

void Logger::configureClassLogLevel(const std::string& className, const std::set<LogLevel>& levels) {
    std::lock_guard<std::mutex> lock(s_logMutex);
    s_classLogLevels[className] = levels;
}

void Logger::setLogFile(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(s_logMutex);
    if (s_logFile.is_open()) {
        s_logFile.close();
    }
    s_logFilePath = filePath;
    s_logFile.open(s_logFilePath, std::ios::app);
}

void Logger::close() {
    std::lock_guard<std::mutex> lock(s_logMutex);
    if (s_logFile.is_open()) {
        s_logFile.close();
    }
}

bool Logger::shouldLog(LogLevel level) {
    auto it = s_classLogLevels.find(m_className);
    if (it == s_classLogLevels.end()) {
        // Default: log all levels if not configured
        return true;
    }
    return it->second.find(level) != it->second.end();
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void Logger::log(LogLevel level, const std::string& message) {
    if (!shouldLog(level)) {
        return;
    }
    
    // Get current time
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    std::string timestamp = oss.str();
    
    // Format log message
    std::ostringstream logMsg;
    logMsg << "[" << timestamp << "] [" << levelToString(level) << "] "
           << "[" << m_className << "] " << message;
    
    std::string formattedMessage = logMsg.str();
    
    // Write to file
    {
        std::lock_guard<std::mutex> lock(s_logMutex);
        if (s_logFile.is_open()) {
            s_logFile << formattedMessage << std::endl;
            s_logFile.flush();
        }
    }
    
    // Also print to console for errors and warnings
    if (level == LogLevel::ERROR || level == LogLevel::WARNING) {
        std::cerr << formattedMessage << std::endl;
    }
}

void Logger::debug(const std::string& message) {
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}
