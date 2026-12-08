#pragma once

#include "ILogger.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <memory>
#include <string>

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::unique_ptr<ILogFormatter> formatter_;
    static LoggingProxy* instance_;

public:
    LoggingProxy(std::unique_ptr<ILogger> logger = nullptr,
                 std::unique_ptr<ILogFormatter> formatter = nullptr);
    ~LoggingProxy() override;

    LoggingProxy(const LoggingProxy&) = delete;
    LoggingProxy& operator=(const LoggingProxy&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;

    
    void setLogger(std::unique_ptr<ILogger> logger);
    bool setLoggerFromString(const std::string& type, const std::string& filename = "shop.log");
    bool setFormatterFromString(const std::string& type);


    static void log(const std::string& source, const std::string& message);
};
