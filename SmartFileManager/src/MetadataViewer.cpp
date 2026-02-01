#include "../include/MetadataViewer.h"
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <stdexcept>

namespace sfms {

namespace fs = std::filesystem;

MetadataViewer::MetadataViewer(Logger& logger) : logger_(logger) {}

void MetadataViewer::display(const std::string& path) {
    if (path.empty()) {
        logger_.log("METADATA", "FAILED: path empty");
        throw std::invalid_argument("Path cannot be empty.");
    }
    try {
        fs::path p(path);
        if (!fs::exists(p)) {
            logger_.log("METADATA", "FAILED: does not exist - " + path);
            throw std::runtime_error("Path does not exist: " + path);
        }
        std::cout << "\n--- Metadata for " << path << " ---\n";
        try {
            std::uintmax_t size = fs::file_size(p);
            std::cout << "Size: " << size << " bytes\n";
        } catch (const fs::filesystem_error&) {
            std::cout << "Size: (unavailable - permission or not a file)\n";
        }
        try {
            auto ftime = fs::last_write_time(p);
            // C++17: file_time_type is implementation-defined; convert to system_clock for display
            using namespace std::chrono;
            auto sysTime = time_point_cast<system_clock::duration>(
                ftime - fs::file_time_type::clock::now() + system_clock::now());
            std::time_t t = system_clock::to_time_t(sysTime);
            std::tm tm_buf;
#ifdef _WIN32
            localtime_s(&tm_buf, &t);
#else
            localtime_r(&t, &tm_buf);
#endif
            char buf[64];
            std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_buf);
            std::cout << "Last modified: " << buf << "\n";
        } catch (const std::exception&) {
            std::cout << "Last modified: (unavailable)\n";
        }
        try {
            auto perms = fs::status(p).permissions();
            auto r = (perms & fs::perms::owner_read) != fs::perms::none;
            auto w = (perms & fs::perms::owner_write) != fs::perms::none;
            auto x = (perms & fs::perms::owner_exec) != fs::perms::none;
            std::cout << "Permissions: read=" << (r ? "yes" : "no")
                      << " write=" << (w ? "yes" : "no")
                      << " execute=" << (x ? "yes" : "no") << "\n";
        } catch (const fs::filesystem_error&) {
            std::cout << "Permissions: (unavailable - permission denied)\n";
        }
        std::cout << std::endl;
        logger_.log("METADATA", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("METADATA", std::string("FAILED: ") + e.what());
        throw;
    }
}

} // namespace sfms
