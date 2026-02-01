#include "../include/FileManager.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>

namespace sfms {

namespace fs = std::filesystem;

FileManager::FileManager(Logger& logger) : logger_(logger) {}

void FileManager::validatePath(const std::string& path) const {
    if (path.empty()) {
        throw std::invalid_argument("Path cannot be empty.");
    }
}

void FileManager::createFile(const std::string& path) {
    validatePath(path);
    try {
        fs::path p(path);
        if (fs::exists(p)) {
            logger_.log("CREATE_FILE", "FAILED: path already exists - " + path);
            throw std::runtime_error("File or path already exists: " + path);
        }
        std::ofstream out(p);
        if (!out) {
            logger_.log("CREATE_FILE", "FAILED: could not create - " + path);
            throw std::runtime_error("Could not create file: " + path);
        }
        out.close();
        logger_.log("CREATE_FILE", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("CREATE_FILE", std::string("FAILED: ") + e.what());
        throw;
    }
}

void FileManager::writeFile(const std::string& path, const std::string& content, bool append) {
    validatePath(path);
    try {
        std::ios_base::openmode mode = std::ios::out;
        if (append) {
            mode |= std::ios::app;
        }
        std::ofstream out(path, mode);
        if (!out) {
            logger_.log("WRITE_FILE", "FAILED: could not open for write - " + path);
            throw std::runtime_error("Could not open file for writing: " + path);
        }
        out << content;
        out.close();
        logger_.log("WRITE_FILE", (append ? "APPEND" : "OVERWRITE") + std::string(" SUCCESS - ") + path);
    } catch (const std::exception& e) {
        logger_.log("WRITE_FILE", std::string("FAILED: ") + e.what());
        throw;
    }
}

std::string FileManager::readFile(const std::string& path) {
    validatePath(path);
    try {
        std::ifstream in(path);
        if (!in) {
            logger_.log("READ_FILE", "FAILED: could not open - " + path);
            throw std::runtime_error("Could not open file for reading: " + path);
        }
        std::string content((std::istreambuf_iterator<char>(in)),
                            std::istreambuf_iterator<char>());
        in.close();
        logger_.log("READ_FILE", "SUCCESS - " + path);
        return content;
    } catch (const std::exception& e) {
        logger_.log("READ_FILE", std::string("FAILED: ") + e.what());
        throw;
    }
}

void FileManager::deleteFile(const std::string& path) {
    validatePath(path);
    try {
        fs::path p(path);
        if (!fs::exists(p)) {
            logger_.log("DELETE_FILE", "FAILED: path does not exist - " + path);
            throw std::runtime_error("File does not exist: " + path);
        }
        if (!fs::is_regular_file(p)) {
            logger_.log("DELETE_FILE", "FAILED: not a regular file - " + path);
            throw std::runtime_error("Path is not a regular file: " + path);
        }
        fs::remove(p);
        logger_.log("DELETE_FILE", "SUCCESS - " + path);
    } catch (const std::exception& e) {
        logger_.log("DELETE_FILE", std::string("FAILED: ") + e.what());
        throw;
    }
}

void FileManager::renameFile(const std::string& oldPath, const std::string& newPath) {
    validatePath(oldPath);
    validatePath(newPath);
    try {
        fs::path oldP(oldPath);
        fs::path newP(newPath);
        if (!fs::exists(oldP)) {
            logger_.log("RENAME_FILE", "FAILED: source does not exist - " + oldPath);
            throw std::runtime_error("Source file does not exist: " + oldPath);
        }
        if (fs::exists(newP)) {
            logger_.log("RENAME_FILE", "FAILED: destination already exists - " + newPath);
            throw std::runtime_error("Destination already exists: " + newPath);
        }
        fs::rename(oldP, newP);
        logger_.log("RENAME_FILE", "SUCCESS - " + oldPath + " -> " + newPath);
    } catch (const std::exception& e) {
        logger_.log("RENAME_FILE", std::string("FAILED: ") + e.what());
        throw;
    }
}

} // namespace sfms
