#include "../include/FileManager.h"
#include "../include/DirectoryManager.h"
#include "../include/SearchEngine.h"
#include "../include/MetadataViewer.h"
#include "../include/Logger.h"
#include <iostream>
#include <string>
#include <limits>

namespace sfms {

static void printMenu() {
    std::cout << "\n==============================\n";
    std::cout << " Smart File Management System\n";
    std::cout << "==============================\n";
    std::cout << "1. Create File\n";
    std::cout << "2. Write File\n";
    std::cout << "3. Read File\n";
    std::cout << "4. Delete File\n";
    std::cout << "5. Rename File\n";
    std::cout << "6. Create Directory\n";
    std::cout << "7. List Directory\n";
    std::cout << "8. Search File\n";
    std::cout << "9. View File Metadata\n";
    std::cout << "0. Exit\n";
    std::cout << "-------------------------------\n";
    std::cout << "Choice: ";
}

/** Read a non-empty line from stdin; returns trimmed string */
static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    size_t start = line.find_first_not_of(" \t");
    if (start == std::string::npos) return "";
    size_t end = line.find_last_not_of(" \t");
    return line.substr(start, end - start + 1);
}

static void run(Logger& logger, FileManager& fm, DirectoryManager& dm,
                SearchEngine& se, MetadataViewer& mv) {
    int choice = -1;
    while (true) {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }
        try {
            switch (choice) {
                case 0:
                    std::cout << "Goodbye.\n";
                    return;
                case 1: {
                    std::string path = readLine("File path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    fm.createFile(path);
                    std::cout << "File created successfully.\n";
                    break;
                }
                case 2: {
                    std::string path = readLine("File path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    std::string content = readLine("Content: ");
                    std::string ap = readLine("Append? (y/n): ");
                    bool append = (ap.size() == 1 && (ap[0] == 'y' || ap[0] == 'Y'));
                    fm.writeFile(path, content, append);
                    std::cout << "Write successful.\n";
                    break;
                }
                case 3: {
                    std::string path = readLine("File path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    std::string content = fm.readFile(path);
                    std::cout << "--- Content ---\n" << content << "\n--- End ---\n";
                    break;
                }
                case 4: {
                    std::string path = readLine("File path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    fm.deleteFile(path);
                    std::cout << "File deleted successfully.\n";
                    break;
                }
                case 5: {
                    std::string oldPath = readLine("Current path: ");
                    std::string newPath = readLine("New path: ");
                    if (oldPath.empty() || newPath.empty()) {
                        std::cout << "Both paths required.\n";
                        break;
                    }
                    fm.renameFile(oldPath, newPath);
                    std::cout << "Rename successful.\n";
                    break;
                }
                case 6: {
                    std::string path = readLine("Directory path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    dm.createDirectory(path);
                    std::cout << "Directory created successfully.\n";
                    break;
                }
                case 7: {
                    std::string path = readLine("Directory path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    dm.listDirectory(path);
                    break;
                }
                case 8: {
                    std::string root = readLine("Search root directory: ");
                    if (root.empty()) { std::cout << "Root path cannot be empty.\n"; break; }
                    std::string mode = readLine("By (1) name or (2) extension? ");
                    if (mode == "1") {
                        std::string name = readLine("Filename: ");
                        if (name.empty()) { std::cout << "Filename required.\n"; break; }
                        se.searchByName(root, name);
                    } else if (mode == "2") {
                        std::string ext = readLine("Extension (e.g. txt): ");
                        se.searchByExtension(root, ext);
                    } else {
                        std::cout << "Enter 1 or 2.\n";
                    }
                    break;
                }
                case 9: {
                    std::string path = readLine("File path: ");
                    if (path.empty()) { std::cout << "Path cannot be empty.\n"; break; }
                    mv.display(path);
                    break;
                }
                default:
                    std::cout << "Invalid choice. Enter 0-9.\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            logger.log("CLI", std::string("User error: ") + e.what());
        }
    }
}

} // namespace sfms

int main() {
    sfms::Logger logger("logs/system.log");
    sfms::FileManager fm(logger);
    sfms::DirectoryManager dm(logger);
    sfms::SearchEngine se(logger);
    sfms::MetadataViewer mv(logger);
    sfms::run(logger, fm, dm, se, mv);
    return 0;
}
