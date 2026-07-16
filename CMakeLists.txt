cmake_minimum_required(VERSION 3.10)
project(SearchEngineAutocomplete LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure include directory path
include_directories(include)

# Define target executable and its source files
add_executable(SearchEngineAutocomplete
    src/main.cpp
    src/Trie.cpp
    src/TrieNode.cpp
)

# Output build messaging info
message(STATUS "Configuring Search Engine Autocomplete with C++17")
