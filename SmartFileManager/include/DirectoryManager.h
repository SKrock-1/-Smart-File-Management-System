#ifndef DIRECTORY_MANAGER_H
#define DIRECTORY_MANAGER_H

#include <string>
#include "Logger.h"

namespace sfms {

/**
 * Handles directory operations: create, delete, list.
 * Uses std::filesystem::directory_iterator; prints Name, Type, Size.
 */
class DirectoryManager {
public:
    explicit DirectoryManager(Logger& logger);

    void createDirectory(const std::string& path);
    void deleteDirectory(const std::string& path);
    void listDirectory(const std::string& path);

private:
    Logger& logger_;
};

} // namespace sfms

#endif // DIRECTORY_MANAGER_H
