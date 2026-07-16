#include "../include/Trie.h"
#include <fstream>
#include <algorithm>
#include <cctype>

Trie::Trie() {
    root = new TrieNode('\0');
}

Trie::~Trie() {
    clear(root);
}

void Trie::clear(TrieNode* node) {
    if (node != nullptr) {
        delete node; // Destructor of TrieNode handles deletion of children recursively
    }
}

std::string Trie::sanitizeString(const std::string& input) const {
    std::string sanitized = "";
    for (char c : input) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            sanitized += std::tolower(static_cast<unsigned char>(c));
        }
    }
    return sanitized;
}

bool Trie::insert(const std::string& word) {
    std::string sanitized = sanitizeString(word);
    if (sanitized.empty()) return false;

    TrieNode* curr = root;
    for (char c : sanitized) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            curr->children[index] = new TrieNode(c);
        }
        curr = curr->children[index];
    }
    
    // Mark end of word. If it was already a word, we prevent duplicate insertion.
    if (!curr->isEndOfWord) {
        curr->isEndOfWord = true;
        curr->searchCount = 1; // Initial popularity count
        return true; // Newly inserted
    } else {
        // If re-inserted, boost searchCount slightly but report it already exists
        curr->searchCount++;
        return false; // Duplicate prevented
    }
}

bool Trie::search(const std::string& word) {
    std::string sanitized = sanitizeString(word);
    if (sanitized.empty()) return false;

    TrieNode* curr = root;
    for (char c : sanitized) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            return false;
        }
        curr = curr->children[index];
    }

    if (curr->isEndOfWord) {
        curr->searchCount++; // Increment search count to indicate search frequency
        searchHistory.push_back(sanitized); // Record search history
        return true;
    }
    return false;
}

bool Trie::deleteWord(const std::string& word) {
    std::string sanitized = sanitizeString(word);
    if (sanitized.empty()) return false;

    // Check if the word actually exists in the Trie
    TrieNode* curr = root;
    for (char c : sanitized) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            return false;
        }
        curr = curr->children[index];
    }
    
    if (!curr->isEndOfWord) {
        return false; // Prefix exists, but not the word itself
    }

    // Word exists, call recursive delete helper starting from the root's child
    int index = sanitized[0] - 'a';
    if (deleteHelper(root->children[index], sanitized, 1)) {
        delete root->children[index];
        root->children[index] = nullptr;
    }
    return true;
}

bool Trie::deleteHelper(TrieNode* current, const std::string& word, size_t depth) {
    if (current == nullptr) {
        return false;
    }

    // Base Case: Reached the end of the word
    if (depth == word.length()) {
        if (current->isEndOfWord) {
            current->isEndOfWord = false; // Unmark as end of word
            current->searchCount = 0;     // Reset search count
            
            // If the node has no children, it can be deleted
            return !current->hasChildren();
        }
        return false;
    }

    // Recursive Case
    int index = word[depth] - 'a';
    if (deleteHelper(current->children[index], word, depth + 1)) {
        // Child can be deleted
        delete current->children[index];
        current->children[index] = nullptr;

        // Parent node can be deleted if it's not the end of another word and has no other children
        return !current->isEndOfWord && !current->hasChildren();
    }

    return false;
}

std::vector<std::string> Trie::prefixSearch(const std::string& prefix) const {
    std::string sanitized = sanitizeString(prefix);
    TrieNode* curr = root;
    for (char c : sanitized) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            return {}; // No matches
        }
        curr = curr->children[index];
    }

    std::vector<std::string> results;
    DFS(curr, sanitized, results);
    return results;
}

std::vector<std::pair<std::string, int>> Trie::autocomplete(const std::string& prefix) const {
    std::string sanitized = sanitizeString(prefix);
    TrieNode* curr = root;
    for (char c : sanitized) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            return {}; // No matches
        }
        curr = curr->children[index];
    }

    std::vector<std::pair<std::string, int>> results;
    dfsWithCountsHelper(curr, sanitized, results);

    // Sort matching keywords: primary key is searchCount (descending), secondary key is alphabetical (ascending)
    std::sort(results.begin(), results.end(), [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    return results;
}

void Trie::displayAllWords() const {
    std::vector<std::string> results;
    DFS(root, "", results);
    if (results.empty()) {
        std::cout << "[Info] Trie is currently empty." << std::endl;
        return;
    }
    std::cout << "\n---------------------------------" << std::endl;
    std::cout << "All Keywords Stored in Trie (" << results.size() << " total):" << std::endl;
    std::cout << "---------------------------------" << std::endl;
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << i + 1 << ". " << results[i] << std::endl;
    }
    std::cout << "---------------------------------" << std::endl;
}

int Trie::countWords() const {
    return countWordsHelper(root);
}

int Trie::countWordsHelper(TrieNode* node) const {
    if (node == nullptr) return 0;
    
    int count = 0;
    if (node->isEndOfWord) {
        count = 1;
    }
    
    for (int i = 0; i < 26; ++i) {
        if (node->children[i] != nullptr) {
            count += countWordsHelper(node->children[i]);
        }
    }
    return count;
}

void Trie::DFS(TrieNode* node, std::string currentPrefix, std::vector<std::string>& results) const {
    if (node == nullptr) return;

    if (node->isEndOfWord) {
        results.push_back(currentPrefix);
    }

    for (int i = 0; i < 26; ++i) {
        if (node->children[i] != nullptr) {
            DFS(node->children[i], currentPrefix + node->children[i]->data, results);
        }
    }
}

void Trie::dfsWithCountsHelper(TrieNode* node, std::string currentPrefix, std::vector<std::pair<std::string, int>>& results) const {
    if (node == nullptr) return;

    if (node->isEndOfWord) {
        results.push_back({currentPrefix, node->searchCount});
    }

    for (int i = 0; i < 26; ++i) {
        if (node->children[i] != nullptr) {
            dfsWithCountsHelper(node->children[i], currentPrefix + node->children[i]->data, results);
        }
    }
}

bool Trie::loadFromFile(const std::string& filepath) {
    std::ifstream inFile(filepath);
    if (!inFile.is_open()) {
        return false;
    }

    std::string line;
    int wordsLoaded = 0;
    while (std::getline(inFile, line)) {
        // Trim carriage return if file has Windows newlines
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::string sanitized = sanitizeString(line);
        if (!sanitized.empty()) {
            insert(sanitized);
            wordsLoaded++;
        }
    }
    inFile.close();
    std::cout << "[Success] Loaded " << wordsLoaded << " keywords from: " << filepath << std::endl;
    return true;
}

bool Trie::saveToFile(const std::string& filepath) const {
    std::ofstream outFile(filepath);
    if (!outFile.is_open()) {
        return false;
    }

    std::vector<std::string> results;
    DFS(root, "", results);
    for (const std::string& word : results) {
        outFile << word << "\n";
    }
    outFile.close();
    return true;
}

const std::vector<std::string>& Trie::getSearchHistory() const {
    return searchHistory;
}

std::vector<std::pair<std::string, int>> Trie::getMostFrequentKeywords(int limit) const {
    std::vector<std::pair<std::string, int>> results;
    dfsWithCountsHelper(root, "", results);

    // Sort: primary descending by popularity, secondary ascending alphabetically
    std::sort(results.begin(), results.end(), [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    if (results.size() > static_cast<size_t>(limit)) {
        results.resize(limit);
    }
    return results;
}

void Trie::clearSearchHistory(bool resetPopularity) {
    searchHistory.clear();
    if (resetPopularity) {
        resetPopularityHelper(root);
    }
}

void Trie::resetPopularityHelper(TrieNode* node) {
    if (node == nullptr) return;
    if (node->isEndOfWord) {
        node->searchCount = 1; // Reset to base starting popularity
    }
    for (int i = 0; i < 26; ++i) {
        if (node->children[i] != nullptr) {
            resetPopularityHelper(node->children[i]);
        }
    }
}

