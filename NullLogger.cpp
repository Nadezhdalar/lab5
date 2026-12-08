#include "NullLogger.h"
#include "LogEvent.h"

void NullLogger::log(const LogEvent& ) {
}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter> ) {
   
}
