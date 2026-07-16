# CXX compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# Output binary name
TARGET = SearchEngineAutocomplete.exe

# Source and header files
SRCS = src/main.cpp src/Trie.cpp src/TrieNode.cpp
HEADERS = include/Trie.h include/TrieNode.h

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

# Clean build artifacts
clean:
	@del /f /q $(TARGET) 2>nul || rm -f $(TARGET)

.PHONY: all clean
