# Smart File Management System - Makefile
# Builds with g++ using C++17. Output: SmartFileManager executable.

CXX      = g++
CXXFLAGS = -std=gnu++17 -Wall -Wextra -I include
SRCDIR   = src
TESTDIR  = tests
INCDIR   = include
OBJDIR   = obj
TARGET   = SmartFileManager
TEST_TARGET = run_tests

SOURCES  = $(SRCDIR)/Logger.cpp \
           $(SRCDIR)/FileManager.cpp \
           $(SRCDIR)/DirectoryManager.cpp \
           $(SRCDIR)/SearchEngine.cpp \
           $(SRCDIR)/MetadataViewer.cpp \
           $(SRCDIR)/main.cpp

OBJECTS  = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))
# Object files for test executable (all modules except main)
TEST_OBJS = $(OBJDIR)/Logger.o $(OBJDIR)/FileManager.o $(OBJDIR)/DirectoryManager.o \
            $(OBJDIR)/SearchEngine.o $(OBJDIR)/MetadataViewer.o $(OBJDIR)/run_tests.o

.PHONY: all clean dirs test

all: dirs $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OBJDIR)/run_tests.o: $(TESTDIR)/run_tests.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(TEST_TARGET): dirs $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(TEST_OBJS)

test: $(TEST_TARGET)
	@./$(TEST_TARGET)

dirs:
	@mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET) $(TEST_TARGET)
