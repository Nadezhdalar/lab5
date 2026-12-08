#pragma once
#include "ILogger.h"
#include "ILogFormatter.h"
#include <memory>

class ConsoleLogger : public ILogger {
private:
    std::unique_ptr<ILogFormatter> formatter_;

public:
   
    explicit ConsoleLogger(std::unique_ptr<ILogFormatter> formatter = nullptr);
    ~ConsoleLogger() override = default;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};
