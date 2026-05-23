#include "pch.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <stdexcept>
#include <mutex>
#include <thread>
#include <queue>
#include <condition_variable>

namespace Utils {

std::string Logger::logFilePath;
std::mutex Logger::logMutex;
std::queue<std::string> Logger::logQueue;
std::condition_variable Logger::logCondition;
bool Logger::isRunning = true;
std::thread Logger::logThread;

void Logger::Initialize(const std::string& directory) {
    std::lock_guard<std::mutex> lock(logMutex);
    if (!logFilePath.empty()) {
        return;
    }

    std::ostringstream oss;
    auto t = std::time(nullptr);
    std::tm tm;
    localtime_s(&tm, &t); // Use localtime_s for thread safety
    oss << directory << "/log_" << std::put_time(&tm, "%Y%m%d_%H%M%S") << ".txt";
    logFilePath = oss.str();

    logThread = std::thread([]() {
        std::ofstream logFile;
        while (isRunning || !logQueue.empty()) {
            std::unique_lock<std::mutex> lock(logMutex);
            logCondition.wait(lock, []() { return !logQueue.empty() || !isRunning; });

            while (!logQueue.empty()) {
                if (!logFile.is_open()) {
                    logFile.open(logFilePath, std::ios::app);
                }

                logFile << logQueue.front() << std::endl;
                logQueue.pop();
            }
        }

        if (logFile.is_open()) {
            logFile.close();
        }
    });
}

void Logger::Shutdown() {
    {
        std::lock_guard<std::mutex> lock(logMutex);
        isRunning = false;
    }
    logCondition.notify_all();
    if (logThread.joinable()) {
        logThread.join();
    }
}

void Logger::Log(const std::string& message) {
    std::ostringstream oss;
    auto t = std::time(nullptr);
    std::tm tm;
    localtime_s(&tm, &t); // Use localtime_s for thread safety
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << " - " << message;

    {
        std::lock_guard<std::mutex> lock(logMutex);
        logQueue.push(oss.str());
    }
    logCondition.notify_one();
}

void Logger::LogError(const std::string& message) {
    Log("ERROR: " + message);
}

void Logger::LogInfo(const std::string& message) {
    Log("INFO: " + message);
}

void Logger::LogSection(const std::string& sectionName) {
    Log("========== " + sectionName + " ==========");
}

} // namespace Utils