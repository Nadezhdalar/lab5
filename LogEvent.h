#pragma once
#include <string>

struct LogEvent {
    std::string timestamp; 
    std::string level;     
    std::string source;   
    std::string message;   

    
    LogEvent(const std::string& level,
             const std::string& source,
             const std::string& message,
             const std::string& timestamp = getCurrentTimestamp());

    
    static std::string getCurrentTimestamp();
};
