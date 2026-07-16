#ifndef TRIE_NODE_H
#define TRIE_NODE_H

#include <iostream>
#include <memory>

/**
 * @class TrieNode
 * @brief Represents a single node in the Trie (Prefix Tree) data structure.
 * 
 * Each node corresponds to a character in a stored string. It contains
 * pointers to its child nodes (representing the next characters), a flag
 * indicating whether it is the end of a valid word, and a search count
 * to rank autocomplete suggestions.
 */
class TrieNode {
public:
    char data;                 ///< The character represented by this node.
    TrieNode* children[26];    ///< Array of pointers to child nodes (indices 0-25 represent 'a'-'z').
    bool isEndOfWord;          ///< True if this node represents the final character of a valid word.
    int searchCount;           ///< Number of times this word has been searched/selected (for autocomplete ranking).

    /**
     * @brief Construct a new TrieNode.
     * @param character The character to associate with this node (default is '\0' for root).
     */
    explicit TrieNode(char character = '\0');

    /**
     * @brief Destructor that recursively deletes child nodes to prevent memory leaks.
     */
    ~TrieNode();

    /**
     * @brief Checks if the node has any active children.
     * @return true if the node has at least one non-null child pointer, false otherwise.
     */
    bool hasChildren() const;
};

#endif // TRIE_NODE_H
