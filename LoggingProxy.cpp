#include "LoggingProxy.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "NullLogger.h"
#include "LogFormatters.h"

LoggingProxy* LoggingProxy::instance_ = nullptr;

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger,
                           std::unique_ptr<ILogFormatter> formatter)
    : currentLogger_(std::move(logger)),
      formatter_(std::move(formatter)) {
    if (!formatter_) {
        formatter_ = std::make_unique<TextFormatter>();
    }
    if (!currentLogger_) {
        currentLogger_ = std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>());
    }
    instance_ = this;
}

LoggingProxy::~LoggingProxy() {
    if (instance_ == this) {
        instance_ = nullptr;
    }
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event);
    }
}

void LoggingProxy::log(const std::string& source, const std::string& message) {
    if (instance_ != nullptr) {
        std::string level = (source == "ERROR") ? "ERROR" : "INFO";
        instance_->log(LogEvent(level, source, message));
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (logger) {
        currentLogger_ = std::move(logger);
    }
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
        if (currentLogger_) {
            currentLogger_->setFormatter(std::move(formatter_));
        }
    }
}

bool LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>(std::make_unique<TextFormatter>()));
        return true;
    } else if (type == "file") {
        setLogger(std::make_unique<FileLogger>(filename, std::make_unique<TextFormatter>()));
        return true;
    } else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
        return true;
    }
    return false;
}

bool LoggingProxy::setFormatterFromString(const std::string& type) {
    if (type == "text" || type == "json" || type == "csv") {
        setFormatter(createFormatter(type));
        return true;
    }
    return false;
}
