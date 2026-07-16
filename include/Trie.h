#ifndef TRIE_H
#define TRIE_H

#include "TrieNode.h"
#include <string>
#include <vector>
#include <utility>

/**
 * @class Trie
 * @brief Represents the Trie (Prefix Tree) data structure for managing search keywords.
 * 
 * Provides methods for keyword insertion, exact search, prefix search, deletion,
 * autocomplete suggestions, total word count, and file I/O operations.
 */
class Trie {
private:
    TrieNode* root; ///< Pointer to the root node of the Trie.
    std::vector<std::string> searchHistory; ///< List of successfully searched queries.

    // Helper functions for recursive operations
    
    /**
     * @brief Recursive helper to delete a word from the Trie.
     * @param current The current TrieNode.
     * @param word The word to delete.
     * @param depth The current index of the character in the word.
     * @return true if the current node can be deleted by its parent, false otherwise.
     */
    bool deleteHelper(TrieNode* current, const std::string& word, size_t depth);

    /**
     * @brief Helper to count all words starting from a given node.
     * @param node The node to start counting from.
     * @return The number of words.
     */
    int countWordsHelper(TrieNode* node) const;

    /**
     * @brief Helper to perform DFS and collect all words starting from a node.
     * @param node The current node.
     * @param currentPrefix The string built so far.
     * @param results Vector to store the accumulated words.
     */
    void dfsHelper(TrieNode* node, std::string currentPrefix, std::vector<std::string>& results) const;

    /**
     * @brief Helper to perform DFS and collect words with their search counts.
     * @param node The current node.
     * @param currentPrefix The string built so far.
     * @param results Vector of pairs storing words and their search counts.
     */
    void dfsWithCountsHelper(TrieNode* node, std::string currentPrefix, std::vector<std::pair<std::string, int>>& results) const;

    /**
     * @brief Helper to clean up memory by deleting a node and all its sub-nodes.
     * @param node The node to delete.
     */
    void clear(TrieNode* node);

    /**
     * @brief Sanitizes a string by converting it to lowercase and removing non-alphabetic characters.
     * @param input The raw input string.
     * @return The sanitized string containing only lowercase letters 'a'-'z'.
     */
    std::string sanitizeString(const std::string& input) const;

    /**
     * @brief Helper to recursively reset search popularity counts for all nodes.
     * @param node The current node.
     */
    void resetPopularityHelper(TrieNode* node);

public:
    /**
     * @brief Construct a new Trie.
     */
    Trie();

    /**
     * @brief Destroy the Trie, releasing all dynamically allocated memory.
     */
    ~Trie();

    /**
     * @brief Insert a keyword into the Trie.
     * @param word The keyword to insert.
     * @return true if the word is new and was successfully inserted, false if the word already exists.
     */
    bool insert(const std::string& word);

    /**
     * @brief Search for an exact keyword in the Trie.
     * @param word The keyword to search for.
     * @return true if the word is found, false otherwise.
     */
    bool search(const std::string& word);

    /**
     * @brief Delete a keyword from the Trie.
     * @param word The keyword to delete.
     * @return true if the word was deleted successfully, false if the word was not found.
     */
    bool deleteWord(const std::string& word);

    /**
     * @brief Performs a prefix search, returning all words that start with the prefix.
     * @param prefix The prefix to search for.
     * @return A vector of matching keywords.
     */
    std::vector<std::string> prefixSearch(const std::string& prefix) const;

    /**
     * @brief Generates ranked autocomplete suggestions based on word search counts.
     * @param prefix The prefix entered by the user.
     * @return A vector of pairs containing suggested keywords and their search frequencies.
     */
    std::vector<std::pair<std::string, int>> autocomplete(const std::string& prefix) const;

    /**
     * @brief Print all keywords stored in the Trie in alphabetical order.
     */
    void displayAllWords() const;

    /**
     * @brief Get the total number of keywords in the Trie.
     * @return The total word count.
     */
    int countWords() const;

    /**
     * @brief Performs Depth-First Search from a given node.
     * @param node The starting node.
     * @param currentPrefix The prefix representing the path to the node.
     * @param results The vector to populate with found words.
     */
    void DFS(TrieNode* node, std::string currentPrefix, std::vector<std::string>& results) const;

    /**
     * @brief Load keywords from a text file, inserting them into the Trie.
     * @param filepath Path to the input file.
     * @return true if loaded successfully, false if the file could not be opened.
     */
    bool loadFromFile(const std::string& filepath);

    /**
     * @brief Save all current keywords in the Trie to a text file.
     * @param filepath Path to the output file.
     * @return true if saved successfully, false if the file could not be opened.
     */
    bool saveToFile(const std::string& filepath) const;

    /**
     * @brief Retrieves the search history.
     * @return Vector of strings representing searched terms in chronological order.
     */
    const std::vector<std::string>& getSearchHistory() const;

    /**
     * @brief Retrieves the most frequently searched keywords.
     * @param limit Maximum number of popular keywords to return.
     * @return Vector of pairs containing keywords and their search count, sorted descending.
     */
    std::vector<std::pair<std::string, int>> getMostFrequentKeywords(int limit) const;

    /**
     * @brief Clears the search history log and optionally resets query frequency counters.
     * @param resetPopularity If true, resets all search counts to 1 (initial state).
     */
    void clearSearchHistory(bool resetPopularity);
};

#endif // TRIE_H
