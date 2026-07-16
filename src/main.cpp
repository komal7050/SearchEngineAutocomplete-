#include "../include/Trie.h"
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// ANSI Escape Codes for Styling
const std::string RESET   = "\033[0m";
const std::string BOLD    = "\033[1m";
const std::string RED     = "\033[1;31m";
const std::string GREEN   = "\033[1;32m";
const std::string YELLOW  = "\033[1;33m";
const std::string BLUE    = "\033[1;34m";
const std::string MAGENTA = "\033[1;35m";
const std::string CYAN    = "\033[1;36m";
const std::string GRAY    = "\033[90m";

// Utility function to clear the input buffer on failure
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Function to print a stylized, colored menu banner
void printBanner() {
    std::cout << CYAN << "\n╔═════════════════════════════════════════════════════╗" << RESET << std::endl;
    std::cout << CYAN << "║" << BOLD << GREEN << "         SEARCH ENGINE AUTOCOMPLETE SYSTEM           " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║" << GRAY << "                 (C++17 Trie OOP)                    " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "╠═════════════════════════════════════════════════════╣" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 1. Insert Keyword                                 " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 2. Search Keyword (Exact Match)                   " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 3. Delete Keyword                                 " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 4. Prefix Search                                  " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 5. Autocomplete Suggestions                       " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 6. Display All Keywords                           " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 7. Count Total Keywords                           " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 8. View Search History (Recent Queries)           " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << " 9. View Most Frequently Searched Keywords         " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << "10. Clear Search History & Popularity              " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << "11. Load Keywords From File                        " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << YELLOW << "12. Save Keywords Into File                        " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "║ " << RED    << "13. Exit                                           " << CYAN << "║" << RESET << std::endl;
    std::cout << CYAN << "╚═════════════════════════════════════════════════════╝" << RESET << std::endl;
    std::cout << BOLD << "Select an option (1-13): " << RESET;
}

int main() {
    // Enable ANSI Virtual Terminal colors on Windows systems
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    Trie searchEngine;
    const std::string defaultFile = "data/keywords.txt";

    std::cout << MAGENTA << "[System] Initializing Autocomplete Engine..." << RESET << std::endl;
    
    // Attempt to load keywords from default file on startup
    if (!searchEngine.loadFromFile(defaultFile)) {
        std::cout << YELLOW << "[Warning] Default file '" << defaultFile << "' not found." << RESET << std::endl;
        std::cout << YELLOW << "[Warning] Please create the file or load/save manually." << RESET << std::endl;
    }

    int choice = 0;
    std::string input;

    while (true) {
        printBanner();
        if (!(std::cin >> choice)) {
            std::cout << RED << "\n[Error] Invalid choice! Please enter a number." << RESET << std::endl;
            clearInputBuffer();
            continue;
        }

        clearInputBuffer(); // Clear newline after numeric input

        if (choice == 13) {
            std::cout << GREEN << "\n[System] Exiting Search Engine Autocomplete System. Goodbye!" << RESET << std::endl;
            break;
        }

        switch (choice) {
            case 1: {
                std::cout << "\nEnter keyword to insert: ";
                std::getline(std::cin, input);
                if (input.empty()) {
                    std::cout << RED << "[Error] Keyword cannot be empty." << RESET << std::endl;
                } else {
                    auto start = std::chrono::high_resolution_clock::now();
                    bool isNew = searchEngine.insert(input);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

                    if (isNew) {
                        std::cout << GREEN << "[Success] Keyword \"" << input << "\" inserted successfully." << RESET << std::endl;
                    } else {
                        std::cout << YELLOW << "[Duplicate Blocked] Keyword \"" << input << "\" already exists (popularity count boosted)." << RESET << std::endl;
                    }
                    std::cout << GRAY << "Operation completed in " << std::fixed << std::setprecision(2) << (elapsed / 1000.0) << " microseconds." << RESET << std::endl;
                }
                break;
            }
            case 2: {
                std::cout << "\nEnter keyword to search: ";
                std::getline(std::cin, input);
                if (input.empty()) {
                    std::cout << RED << "[Error] Search keyword cannot be empty." << RESET << std::endl;
                } else {
                    auto start = std::chrono::high_resolution_clock::now();
                    bool found = searchEngine.search(input);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

                    if (found) {
                        std::cout << GREEN << "[Found] \"" << input << "\" exists in the search index (Search popularity incremented)." << RESET << std::endl;
                    } else {
                        std::cout << RED << "[Not Found] \"" << input << "\" was not found in the search index." << RESET << std::endl;
                    }
                    std::cout << GRAY << "Search completed in " << std::fixed << std::setprecision(2) << (elapsed / 1000.0) << " microseconds." << RESET << std::endl;
                }
                break;
            }
            case 3: {
                std::cout << "\nEnter keyword to delete: ";
                std::getline(std::cin, input);
                if (input.empty()) {
                    std::cout << RED << "[Error] Keyword cannot be empty." << RESET << std::endl;
                } else {
                    auto start = std::chrono::high_resolution_clock::now();
                    bool deleted = searchEngine.deleteWord(input);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

                    if (deleted) {
                        std::cout << GREEN << "[Success] \"" << input << "\" deleted from search index." << RESET << std::endl;
                    } else {
                        std::cout << RED << "[Error] \"" << input << "\" does not exist in the search index." << RESET << std::endl;
                    }
                    std::cout << GRAY << "Deletion completed in " << std::fixed << std::setprecision(2) << (elapsed / 1000.0) << " microseconds." << RESET << std::endl;
                }
                break;
            }
            case 4: {
                std::cout << "\nEnter prefix to search: ";
                std::getline(std::cin, input);
                {
                    auto start = std::chrono::high_resolution_clock::now();
                    std::vector<std::string> results = searchEngine.prefixSearch(input);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

                    if (results.empty()) {
                        std::cout << RED << "[No Results] No keywords start with \"" << input << "\"." << RESET << std::endl;
                    } else {
                        std::cout << GREEN << "\nKeywords starting with \"" << input << "\":" << RESET << std::endl;
                        for (size_t i = 0; i < results.size(); ++i) {
                            std::cout << "  - " << results[i] << std::endl;
                        }
                    }
                    std::cout << GRAY << "Prefix search completed in " << std::fixed << std::setprecision(2) << (elapsed / 1000.0) << " microseconds." << RESET << std::endl;
                }
                break;
            }
            case 5: {
                std::cout << "\nEnter prefix for autocomplete suggestions: ";
                std::getline(std::cin, input);
                {
                    auto start = std::chrono::high_resolution_clock::now();
                    std::vector<std::pair<std::string, int>> suggestions = searchEngine.autocomplete(input);
                    auto end = std::chrono::high_resolution_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

                    if (suggestions.empty()) {
                        std::cout << RED << "[No Suggestions] No autocomplete matches found for \"" << input << "\"." << RESET << std::endl;
                    } else {
                        std::cout << GREEN << "\nAutocomplete Suggestions for \"" << input << "\" (ranked by search count):" << RESET << std::endl;
                        std::cout << std::left << std::setw(25) << "  Keyword" << std::setw(15) << "Search Popularity" << std::endl;
                        std::cout << "  -------------------------------------------------" << std::endl;
                        for (const auto& pair : suggestions) {
                            std::cout << "  " << std::left << std::setw(25) << pair.first 
                                      << std::setw(15) << pair.second << std::endl;
                        }
                    }
                    std::cout << GRAY << "Autocomplete suggested in " << std::fixed << std::setprecision(2) << (elapsed / 1000.0) << " microseconds." << RESET << std::endl;
                }
                break;
            }
            case 6: {
                searchEngine.displayAllWords();
                break;
            }
            case 7: {
                int total = searchEngine.countWords();
                std::cout << GREEN << "\nTotal Keywords in Search Engine: " << total << RESET << std::endl;
                break;
            }
            case 8: {
                const auto& history = searchEngine.getSearchHistory();
                if (history.empty()) {
                    std::cout << YELLOW << "\n[Info] Search history is currently empty." << RESET << std::endl;
                } else {
                    std::cout << GREEN << "\nSearch History (Most Recent Queries - Chronological):" << RESET << std::endl;
                    int startIdx = history.size() > 10 ? history.size() - 10 : 0;
                    for (size_t i = startIdx; i < history.size(); ++i) {
                        std::cout << "  " << (i + 1) << ". " << history[i] << std::endl;
                    }
                }
                break;
            }
            case 9: {
                int limit = 10;
                std::cout << "\nEnter maximum number of popular keywords to show (default 10): ";
                std::string limitInput;
                std::getline(std::cin, limitInput);
                if (!limitInput.empty()) {
                    try {
                        limit = std::stoi(limitInput);
                    } catch (...) {
                        limit = 10;
                    }
                }

                auto popular = searchEngine.getMostFrequentKeywords(limit);
                if (popular.empty()) {
                    std::cout << YELLOW << "\n[Info] No search frequency data available yet." << RESET << std::endl;
                } else {
                    std::cout << GREEN << "\nMost Frequently Searched Keywords (Top " << limit << "):" << RESET << std::endl;
                    std::cout << std::left << std::setw(25) << "  Keyword" << std::setw(15) << "Search Popularity" << std::endl;
                    std::cout << "  -------------------------------------------------" << std::endl;
                    for (const auto& pair : popular) {
                        std::cout << "  " << std::left << std::setw(25) << pair.first 
                                  << std::setw(15) << pair.second << std::endl;
                    }
                }
                break;
            }
            case 10: {
                std::cout << "\nDo you want to reset search popularity metrics for all keywords as well? (y/n): ";
                std::getline(std::cin, input);
                bool resetPopularity = (input == "y" || input == "Y");
                searchEngine.clearSearchHistory(resetPopularity);
                std::cout << GREEN << "[Success] Search history cleared" 
                          << (resetPopularity ? " and search popularity metrics reset." : ".") << RESET << std::endl;
                break;
            }
            case 11: {
                std::cout << "\nEnter path of the file to load from (default: " << defaultFile << "): ";
                std::string path;
                std::getline(std::cin, path);
                if (path.empty()) {
                    path = defaultFile;
                }
                if (!searchEngine.loadFromFile(path)) {
                    std::cout << RED << "[Error] Could not open file: " << path << RESET << std::endl;
                }
                break;
            }
            case 12: {
                std::cout << "\nEnter path of the file to save into (default: " << defaultFile << "): ";
                std::string path;
                std::getline(std::cin, path);
                if (path.empty()) {
                    path = defaultFile;
                }
                if (searchEngine.saveToFile(path)) {
                    std::cout << GREEN << "[Success] Keywords saved successfully into: " << path << RESET << std::endl;
                } else {
                    std::cout << RED << "[Error] Could not open file for writing: " << path << RESET << std::endl;
                }
                break;
            }
            default: {
                std::cout << RED << "\n[Error] Invalid menu choice. Please select 1-13." << RESET << std::endl;
                break;
            }
        }
    }

    return 0;
}
