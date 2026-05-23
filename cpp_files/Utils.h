#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <thread>

namespace Utils {

class Logger {
public:
    static void Initialize(const std::string& directory);
    static void Shutdown();
    static void Log(const std::string& message);
    static void LogError(const std::string& message);
    static void LogInfo(const std::string& message);
    static void LogSection(const std::string& sectionName);

private:
    static std::string logFilePath;
    static std::mutex logMutex;
    static std::queue<std::string> logQueue;
    static std::condition_variable logCondition;
    static bool isRunning;
    static std::thread logThread;
};

} // namespace Utils

#endif // UTILS_H