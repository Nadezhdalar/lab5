#pragma once
#include <string>


struct LogEvent;

class ILogFormatter {
public:
   
    virtual ~ILogFormatter() = default;

    virtual std::string format(const LogEvent& event) const = 0;
};
