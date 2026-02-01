#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>

namespace sfms {

/**
 * Central logging system for the Smart File Management System.
 * Writes to logs/system.log with timestamped entries.
 * Auto-creates log directory if missing. Safe for use across all modules.
 */
class Logger {
public:
    explicit Logger(const std::string& logFilePath = "logs/system.log");
    ~Logger();

    // Non-copyable; allow move if needed for container use
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    /**
     * Log an operation with status.
     * Format: [YYYY-MM-DD HH:MM:SS] OPERATION - STATUS
     */
    void log(const std::string& operation, const std::string& status);

private:
    std::string logFilePath_;
    std::ofstream logStream_;
    std::mutex mutex_;

    /** Returns current timestamp as [YYYY-MM-DD HH:MM:SS] */
    std::string getTimestamp() const;
    /** Ensures log directory exists; creates it if missing */
    void ensureLogDirectory();
};

} // namespace sfms

#endif // LOGGER_H
