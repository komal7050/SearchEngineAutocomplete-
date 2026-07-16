#include "../include/TrieNode.h"

TrieNode::TrieNode(char character) 
    : data(character), isEndOfWord(false), searchCount(0) {
    // Initialize all child pointers to nullptr
    for (int i = 0; i < 26; ++i) {
        children[i] = nullptr;
    }
}

TrieNode::~TrieNode() {
    // Recursively delete all children. This safely cleans up the trie.
    for (int i = 0; i < 26; ++i) {
        if (children[i] != nullptr) {
            delete children[i];
            children[i] = nullptr;
        }
    }
}

bool TrieNode::hasChildren() const {
    for (int i = 0; i < 26; ++i) {
        if (children[i] != nullptr) {
            return true;
        }
    }
    return false;
}
