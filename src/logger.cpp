#include "logger.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

std::string timestamp() {
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm tm{};
    localtime_r(&now, &tm);
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

void write(const std::string& level, const std::string& message) {
    const char* path = std::getenv("LOG_FILE");
    std::ofstream file(path != nullptr && *path != '\0' ? path : "sis.log", std::ios::app);
    // If the log file cannot be opened we do not stop the program, we just skip file logging.
    if (file) {
        file << timestamp() << " [" << level << "] " << message << '\n';
    }
}

}  // namespace

namespace logger {

void info(const std::string& message) {
    write("INFO", message);
}

void error(const std::string& message) {
    write("ERROR", message);
    std::cerr << "ERROR: " << message << std::endl;
}

}  // namespace logger
