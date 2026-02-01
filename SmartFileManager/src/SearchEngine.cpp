#include "../include/SearchEngine.h"
#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace sfms {

namespace fs = std::filesystem;

SearchEngine::SearchEngine(Logger& logger) : logger_(logger) {}

bool SearchEngine::equalsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

void SearchEngine::searchByName(const std::string& rootPath, const std::string& filename) {
    if (rootPath.empty()) {
        logger_.log("SEARCH_BY_NAME", "FAILED: root path empty");
        throw std::invalid_argument("Root path cannot be empty.");
    }
    try {
        fs::path root(rootPath);
        if (!fs::exists(root) || !fs::is_directory(root)) {
            logger_.log("SEARCH_BY_NAME", "FAILED: invalid root - " + rootPath);
            throw std::runtime_error("Root path does not exist or is not a directory: " + rootPath);
        }
        std::cout << "\n--- Files matching name \"" << filename << "\" under " << rootPath << " ---\n";
        size_t count = 0;
        for (const auto& entry : fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied)) {
            if (entry.is_regular_file() && equalsIgnoreCase(entry.path().filename().string(), filename)) {
                std::cout << entry.path().string() << "\n";
                ++count;
            }
        }
        std::cout << "Total: " << count << " match(es).\n\n";
        logger_.log("SEARCH_BY_NAME", "SUCCESS - root=" + rootPath + " name=" + filename);
    } catch (const std::exception& e) {
        logger_.log("SEARCH_BY_NAME", std::string("FAILED: ") + e.what());
        throw;
    }
}

void SearchEngine::searchByExtension(const std::string& rootPath, const std::string& extension) {
    if (rootPath.empty()) {
        logger_.log("SEARCH_BY_EXT", "FAILED: root path empty");
        throw std::invalid_argument("Root path cannot be empty.");
    }
    std::string ext = extension;
    if (!ext.empty() && ext[0] != '.') {
        ext = "." + ext;
    }
    try {
        fs::path root(rootPath);
        if (!fs::exists(root) || !fs::is_directory(root)) {
            logger_.log("SEARCH_BY_EXT", "FAILED: invalid root - " + rootPath);
            throw std::runtime_error("Root path does not exist or is not a directory: " + rootPath);
        }
        std::cout << "\n--- Files with extension \"" << ext << "\" under " << rootPath << " ---\n";
        size_t count = 0;
        for (const auto& entry : fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied)) {
            if (entry.is_regular_file()) {
                std::string entryExt = entry.path().extension().string();
                if (equalsIgnoreCase(entryExt, ext)) {
                    std::cout << entry.path().string() << "\n";
                    ++count;
                }
            }
        }
        std::cout << "Total: " << count << " match(es).\n\n";
        logger_.log("SEARCH_BY_EXT", "SUCCESS - root=" + rootPath + " ext=" + ext);
    } catch (const std::exception& e) {
        logger_.log("SEARCH_BY_EXT", std::string("FAILED: ") + e.what());
        throw;
    }
}

} // namespace sfms
