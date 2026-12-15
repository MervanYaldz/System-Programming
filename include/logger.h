#ifndef SIS_LOGGER_H
#define SIS_LOGGER_H

#include <string>

// Very small logger.
// Every line goes to the log file (LOG_FILE env variable, default "sis.log").
// Errors are also printed to stderr so the user sees them.
namespace logger {

void info(const std::string& message);
void error(const std::string& message);

}  // namespace logger

#endif
