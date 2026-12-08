#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(const std::string& level,
                   const std::string& source,
                   const std::string& message,
                   const std::string& timestamp)
    : timestamp(timestamp), level(level), source(source), message(message) {}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &now_time);
#else
    localtime_r(&now_time, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}
