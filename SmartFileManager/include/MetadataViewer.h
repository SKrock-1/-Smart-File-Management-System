#ifndef METADATA_VIEWER_H
#define METADATA_VIEWER_H

#include <string>
#include "Logger.h"

namespace sfms {

/**
 * Displays file metadata: size, last modified time, permissions.
 * Uses std::filesystem::status; handles permission errors gracefully.
 */
class MetadataViewer {
public:
    explicit MetadataViewer(Logger& logger);

    void display(const std::string& path);

private:
    Logger& logger_;
};

} // namespace sfms

#endif // METADATA_VIEWER_H
