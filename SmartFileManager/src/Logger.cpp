#include "../include/Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <filesystem>

namespace sfms {

namespace fs = std::filesystem;

Logger::Logger(const std::string& logFilePath) : logFilePath_(logFilePath) {
    ensureLogDirectory();
    logStream_.open(logFilePath_, std::ios::app);
}

Logger::~Logger() {
    if (logStream_.is_open()) {
        logStream_.close();
    }
}

void Logger::log(const std::string& operation, const std::string& status) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (logStream_.is_open()) {
        logStream_ << getTimestamp() << " " << operation << " - " << status << std::endl;
        logStream_.flush();
    }
}

std::string Logger::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf;
#ifdef _WIN32
    localtime_s(&tm_buf, &time);
#else
    localtime_r(&time, &tm_buf);
#endif
    std::ostringstream oss;
    oss << "[" << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S") << "]";
    return oss.str();
}

void Logger::ensureLogDirectory() {
    fs::path p(logFilePath_);
    fs::path dir = p.parent_path();
    if (!dir.empty() && !fs::exists(dir)) {
        fs::create_directories(dir);
    }
}

} // namespace sfms
