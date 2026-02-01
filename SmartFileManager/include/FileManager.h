#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include "Logger.h"

namespace sfms {

/**
 * Handles file operations: create, read, write, delete, rename.
 * Uses fstream/ifstream/ofstream; validates paths; logs every operation via Logger.
 */
class FileManager {
public:
    explicit FileManager(Logger& logger);

    void createFile(const std::string& path);
    void writeFile(const std::string& path, const std::string& content, bool append = false);
    std::string readFile(const std::string& path);
    void deleteFile(const std::string& path);
    void renameFile(const std::string& oldPath, const std::string& newPath);

private:
    Logger& logger_;

    /** Check path is non-empty and safe for use; throw on invalid */
    void validatePath(const std::string& path) const;
};

} // namespace sfms

#endif // FILE_MANAGER_H
