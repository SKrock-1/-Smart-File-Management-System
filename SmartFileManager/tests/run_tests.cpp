/**
 * Smart File Management System - Test suite
 * Standard-library only; no external test framework.
 * Uses a temporary directory; all tests are isolated and cleaned up.
 */

#include "Logger.h"
#include "FileManager.h"
#include "DirectoryManager.h"
#include "SearchEngine.h"
#include "MetadataViewer.h"
#include <filesystem>
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

namespace fs = std::filesystem;

static int fail_count = 0;
static std::string test_root;

#define ASSERT(cond, msg) do { \
    if (!(cond)) { \
        std::cerr << "  FAIL: " << (msg) << std::endl; \
        ++fail_count; \
    } \
} while (0)

#define ASSERT_THROWS(expr, msg) do { \
    bool threw = false; \
    try { (void)(expr); } \
    catch (...) { threw = true; } \
    if (!threw) { std::cerr << "  FAIL: expected exception - " << (msg) << std::endl; ++fail_count; } \
} while (0)

static std::string path(const std::string& p) {
    return (fs::path(test_root) / p).string();
}

static void test_logger() {
    std::cout << "[Logger]" << std::endl;
    std::string log_file = path("test.log");
    sfms::Logger logger(log_file);
    logger.log("TEST_OP", "SUCCESS");
    logger.log("TEST_OP", "FAILED: reason");
    std::ifstream in(log_file);
    ASSERT(in.good(), "log file created");
    std::string line;
    std::getline(in, line);
    ASSERT(line.find("[20") != std::string::npos || line.find("[19") != std::string::npos, "timestamp format");
    ASSERT(line.find("TEST_OP") != std::string::npos, "operation in log");
    ASSERT(line.find("SUCCESS") != std::string::npos, "status in log");
    in.close();
}

static void test_file_manager(sfms::Logger& logger) {
    std::cout << "[FileManager]" << std::endl;
    sfms::FileManager fm(logger);
    std::string f = path("f1.txt");

    fm.createFile(f);
    ASSERT(fs::exists(f) && fs::is_regular_file(f), "createFile");

    fm.writeFile(f, "hello", false);
    ASSERT(fm.readFile(f) == "hello", "writeFile/readFile overwrite");

    fm.writeFile(f, " world", true);
    ASSERT(fm.readFile(f) == "hello world", "writeFile append");

    std::string f2 = path("f2.txt");
    fm.renameFile(f, f2);
    ASSERT(!fs::exists(f) && fs::exists(f2), "renameFile");
    ASSERT(fm.readFile(f2) == "hello world", "content after rename");

    fm.deleteFile(f2);
    ASSERT(!fs::exists(f2), "deleteFile");

    ASSERT_THROWS(fm.createFile(""), "createFile empty path throws");
    ASSERT_THROWS(fm.readFile(path("nonexistent.txt")), "readFile missing throws");
}

static void test_directory_manager(sfms::Logger& logger) {
    std::cout << "[DirectoryManager]" << std::endl;
    sfms::DirectoryManager dm(logger);
    std::string d = path("dir1");
    std::string d2 = path("dir1/sub");

    dm.createDirectory(d);
    ASSERT(fs::exists(d) && fs::is_directory(d), "createDirectory");

    dm.createDirectory(d2);
    ASSERT(fs::exists(d2), "createDirectory nested");

    dm.listDirectory(d);
    dm.listDirectory(test_root);

    dm.deleteDirectory(d);
    ASSERT(!fs::exists(d), "deleteDirectory");

    ASSERT_THROWS(dm.listDirectory(path("nonexistent_dir")), "listDirectory invalid throws");
}

static void test_search_engine(sfms::Logger& logger) {
    std::cout << "[SearchEngine]" << std::endl;
    sfms::SearchEngine se(logger);
    sfms::FileManager fm(logger);
    sfms::DirectoryManager dm(logger);

    std::string d = path("search_root");
    dm.createDirectory(d);
    fm.createFile(path("search_root/a.TXT"));
    fm.createFile(path("search_root/b.txt"));
    fm.createFile(path("search_root/c.log"));
    dm.createDirectory(path("search_root/nested"));
    fm.createFile(path("search_root/nested/a.TXT"));

    se.searchByName(d, "a.TXT");
    se.searchByExtension(d, "txt");
    se.searchByExtension(d, ".log");

    dm.deleteDirectory(d);
    ASSERT(!fs::exists(d), "search cleanup");
}

static void test_metadata_viewer(sfms::Logger& logger) {
    std::cout << "[MetadataViewer]" << std::endl;
    sfms::MetadataViewer mv(logger);
    sfms::FileManager fm(logger);
    std::string f = path("meta.txt");
    fm.createFile(f);
    fm.writeFile(f, "x", false);

    mv.display(f);

    ASSERT(fs::file_size(f) >= 1u, "file has size");
    fm.deleteFile(f);
    ASSERT_THROWS(mv.display(path("nonexistent")), "display missing path throws");
}

static void test_error_handling(sfms::Logger& logger) {
    std::cout << "[Error handling]" << std::endl;
    sfms::FileManager fm(logger);
    sfms::DirectoryManager dm(logger);
    std::string f = path("err_f.txt");
    fm.createFile(f);

    ASSERT_THROWS(fm.createFile(f), "createFile over existing throws");
    ASSERT_THROWS(fm.deleteFile(path("no_such_file")), "deleteFile missing throws");
    ASSERT_THROWS(fm.renameFile(path("no_such_file"), path("dest.txt")), "renameFile missing source throws");

    fm.deleteFile(f);
}

int main() {
    test_root = (fs::temp_directory_path() / "sfms_test").string();
    fs::create_directories(test_root);
    std::cout << "Test root: " << test_root << std::endl;

    std::string log_file = path("system.log");
    sfms::Logger logger(log_file);

    test_logger();
    test_file_manager(logger);
    test_directory_manager(logger);
    test_search_engine(logger);
    test_metadata_viewer(logger);
    test_error_handling(logger);

    fs::remove_all(test_root);

    if (fail_count > 0) {
        std::cerr << "\nTotal failures: " << fail_count << std::endl;
        return 1;
    }
    std::cout << "\nAll tests passed." << std::endl;
    return 0;
}
