#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

class Logger {
private:
    std::ofstream logFile;

public:
    Logger();//конструктор
    ~Logger();//деструктор
    void log(const std::string& action);
};