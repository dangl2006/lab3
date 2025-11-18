#include "Logger.h"

Logger::Logger() {
    logFile.open("user_actions.log", std::ios::app);
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const std::string& action) {
    if (logFile.is_open()) {
        logFile << action << std::endl;
    }
}