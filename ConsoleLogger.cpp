#include "ConsoleLogger.h"
#include "LogFormatters.h"
#include "LogEvent.h"
#include <iostream>

ConsoleLogger::ConsoleLogger(std::unique_ptr<ILogFormatter> formatter)
    : formatter_(std::move(formatter)) {
    if (!formatter_) {
        formatter_ = std::make_unique<TextFormatter>();
    }
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << std::endl;
    }
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}
