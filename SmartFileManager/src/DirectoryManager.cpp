#include "../include/DirectoryManager.h"
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <stdexcept>

namespace sfms {

namespace fs = std::filesystem;

DirectoryManager::DirectoryManager(Logger& logger) : logger_(logger) {}

void DirectoryManager::createDirectory(const std::string& path) {
    if (path.empty()) {
        logger_.log("CREATE_DIR", "FAILED: path empty");
        throw std::invalid_argument("Path cannot be empty.");
    }
    try {
        fs::path p(path);
        if (fs::exists(p)) {
            logger_.log("CREATE_DIR", "FAILED: already exists - " + path);
            throw std::runtime_error("Directory already exists: " + path);
        }
        fs::create_directories(p);
        logger_.log("CREATE_DIR", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("CREATE_DIR", std::string("FAILED: ") + e.what());
        throw;
    }
}

void DirectoryManager::deleteDirectory(const std::string& path) {
    if (path.empty()) {
        logger_.log("DELETE_DIR", "FAILED: path empty");
        throw std::invalid_argument("Path cannot be empty.");
    }
    try {
        fs::path p(path);
        if (!fs::exists(p)) {
            logger_.log("DELETE_DIR", "FAILED: does not exist - " + path);
            throw std::runtime_error("Directory does not exist: " + path);
        }
        if (!fs::is_directory(p)) {
            logger_.log("DELETE_DIR", "FAILED: not a directory - " + path);
            throw std::runtime_error("Path is not a directory: " + path);
        }
        fs::remove_all(p);
        logger_.log("DELETE_DIR", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("DELETE_DIR", std::string("FAILED: ") + e.what());
        throw;
    }
}

void DirectoryManager::listDirectory(const std::string& path) {
    if (path.empty()) {
        logger_.log("LIST_DIR", "FAILED: path empty");
        throw std::invalid_argument("Path cannot be empty.");
    }
    try {
        fs::path p(path);
        if (!fs::exists(p)) {
            logger_.log("LIST_DIR", "FAILED: does not exist - " + path);
            throw std::runtime_error("Path does not exist: " + path);
        }
        if (!fs::is_directory(p)) {
            logger_.log("LIST_DIR", "FAILED: not a directory - " + path);
            throw std::runtime_error("Path is not a directory: " + path);
        }
        std::cout << "\n--- Contents of " << path << " ---\n";
        std::cout << std::left << std::setw(40) << "Name" << std::setw(12) << "Type" << "Size\n";
        std::cout << std::string(56, '-') << "\n";
        for (const auto& entry : fs::directory_iterator(p)) {
            std::string name = entry.path().filename().string();
            std::string typeStr = entry.is_directory() ? "Directory" : "File";
            std::string sizeStr = "-";
            if (entry.is_regular_file()) {
                try {
                    sizeStr = std::to_string(fs::file_size(entry.path()));
                } catch (...) {
                    sizeStr = "?";
                }
            }
            std::cout << std::left << std::setw(40) << name << std::setw(12) << typeStr << sizeStr << "\n";
        }
        std::cout << std::endl;
        logger_.log("LIST_DIR", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("LIST_DIR", std::string("FAILED: ") + e.what());
        throw;
    }
}

} // namespace sfms
