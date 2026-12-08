#include "LogFormatters.h"
#include "LogEvent.h"
#include <sstream>
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] "
        << "[" << event.level << "] "
        << "[" << event.source << "] "
        << event.message;
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{"
        << "\"timestamp\": \"" << event.timestamp << "\", "
        << "\"level\": \"" << event.level << "\", "
        << "\"source\": \"" << event.source << "\", "
        << "\"message\": \"" << event.message << "\""
        << "}";
    return oss.str();
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << event.timestamp << ";"
        << event.level << ";"
        << event.source << ";"
        << event.message;
    return oss.str();
}

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") {
        return std::make_unique<TextFormatter>();
    } else if (type == "json") {
        return std::make_unique<JsonFormatter>();
    } else if (type == "csv") {
        return std::make_unique<CsvFormatter>();
    }
    throw std::invalid_argument("Неизвестный формат: " + type);
}
