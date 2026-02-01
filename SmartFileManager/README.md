# Smart File Management System

A menu-driven command-line application for managing files and directories, built in C++17 to demonstrate strong fundamentals, OOP design, and clean engineering suitable for resumes and internship interviews.

## Project Overview

The **Smart File Management System (SFMS)** lets users perform common file and directory operations from the terminal: create/read/write/delete/rename files, create/delete/list directories, search by name or extension, and view file metadata. All operations are logged to a central log file, and errors are handled with clear messages and optional logging.

## Features

- **File operations**: Create, write (append/overwrite), read, delete, rename
- **Directory operations**: Create, delete, list (name, type, size)
- **Search**: Recursive search by filename or extension (case-insensitive)
- **Metadata**: View file size, last modified time, and permissions
- **Logging**: Timestamped log entries in `logs/system.log` for all operations
- **CLI**: Simple numbered menu with input validation and error handling

## Tech Stack

- **Language**: C++17
- **Libraries**: STL, `<fstream>`, `<filesystem>`, `<chrono>`, `<mutex>`
- **Paradigm**: Object-oriented design, no global variables
- **Build**: Make, g++
- **Version control**: Git-friendly layout

## Folder Structure

```
SmartFileManager/
├── src/
│   ├── FileManager.cpp
│   ├── DirectoryManager.cpp
│   ├── SearchEngine.cpp
│   ├── MetadataViewer.cpp
│   ├── Logger.cpp
│   └── main.cpp
├── include/
│   ├── FileManager.h
│   ├── DirectoryManager.h
│   ├── SearchEngine.h
│   ├── MetadataViewer.h
│   └── Logger.h
├── tests/
│   └── run_tests.cpp
├── logs/
│   └── system.log
├── README.md
└── Makefile
```

## How to Build & Run

### Prerequisites

- **g++** with C++17 support (e.g. GCC 8+ or MSVC with `/std:c++17`)
- **Make** (GNU Make on Linux/macOS; on Windows use MinGW Make or WSL)

### Build

```bash
cd SmartFileManager
make
```

### Run

```bash
./SmartFileManager
```

The program will show a menu; enter a number (0–9) to choose an action. Logs are written to `logs/system.log` (directory is created automatically if missing).

### Clean

```bash
make clean
```

Removes the executable(s) and object files.

### Run Tests

Standard-library-only test suite; no external framework. Uses a temporary directory and cleans up after run.

```bash
make test
```

This builds `run_tests` (if needed) and runs it. Exit code 0 means all tests passed.

## Learning Outcomes

- **OOP**: Separate classes for file, directory, search, metadata, and logging; dependency injection (e.g. `Logger&`) for testability and reuse
- **File system**: Use of `std::filesystem` for paths, iteration, status, and permissions; `fstream`/`ifstream`/`ofstream` for file I/O
- **Error handling**: Path validation, meaningful exceptions, user-friendly messages, and logging of failures
- **Maintainability**: Short functions, `const` and references, clear naming, and comments that explain intent
- **Interview readiness**: Structure and behavior are easy to walk through and explain (modules, responsibilities, error handling, logging)

## Future Enhancements

- Copy/move file or directory
- Recursive directory listing with depth limit
- Simple wildcard or regex search
- Configuration file for default paths or log location

## License

This project is for educational and portfolio use.
