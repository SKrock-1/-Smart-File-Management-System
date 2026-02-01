#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include "Logger.h"

namespace sfms {

/**
 * Recursive file search by name or extension.
 * Uses std::filesystem::recursive_directory_iterator; case-insensitive matching.
 */
class SearchEngine {
public:
    explicit SearchEngine(Logger& logger);

    void searchByName(const std::string& rootPath, const std::string& filename);
    void searchByExtension(const std::string& rootPath, const std::string& extension);

private:
    Logger& logger_;

    /** Case-insensitive string equality */
    static bool equalsIgnoreCase(const std::string& a, const std::string& b);
};

} // namespace sfms

#endif // SEARCH_ENGINE_H
