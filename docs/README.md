# Search Engine Autocomplete System (Trie Data Structure in C++17)

A high-performance, professional engineering-level console application implemented in modern C++17 that simulates the autocomplete and suggestion features of search engines. Using the **Trie (Prefix Tree)** data structure, the system delivers instantaneous keyword matching, autocomplete suggestions ranked by query frequency, search history logging, and execution-time analysis.

---

## Table of Contents
1. [Project Introduction](#project-introduction)
2. [Objectives](#objectives)
3. [Enhanced Features](#enhanced-features)
4. [Folder Structure](#folder-structure)
5. [Trie Data Structure & Algorithms](#trie-data-structure--algorithms)
   - [Trie Explanation](#trie-explanation)
   - [Algorithms Used](#algorithms-used)
6. [Complexity Analysis](#complexity-analysis)
   - [Time Complexity](#time-complexity)
   - [Space Complexity](#space-complexity)
7. [Installation & Requirements](#installation--requirements)
8. [Compilation & Build Systems](#compilation--build-systems)
   - [Direct g++ Compilation (Recommended)](#direct-g-compilation-recommended)
   - [Makefile Compilation](#makefile-compilation)
9. [Execution & User Guide](#execution--user-guide)
10. [Future Scope](#future-scope)
11. [License](#license)

---

## Project Introduction

Search engine autocomplete is a critical feature of modern web search engines (like Google, Bing, or DuckDuckGo) that dynamically completes query entries as users type. At the heart of these features are high-performance data structures capable of querying massive lexicons in fractions of a millisecond. 

This project implements a complete autocomplete index in C++17 using a Trie. Keywords are automatically converted to lowercase and sanitized. Searches boost keyword search counts, allowing the system to suggest autocomplete listings sorted by popularity and query frequency.

---

## Objectives

- **High-Performance Prefix Queries:** Build an lookup index capable of $O(L)$ query time (where $L$ is word length), independent of dictionary size.
- **Smart Autocomplete:** Rank results dynamically using keyword search counters.
- **Memory Optimization:** Implement recursive deletion of unused nodes up the tree path to prevent memory leaks and dangling pointers.
- **Search History Tracking:** Maintain a chronological search log of queries.
- **Chrono execution metrics:** Log and print operations timing in microseconds ($\mu s$).
- **100% Native C++17:** Build a highly portable console app using only standard STL components without third-party dependencies.

---

## Enhanced Features

1. **Insert Keyword:** Adds a new search term to the system. Normalizes text by converting to lowercase and stripping out invalid non-alphabetic characters. Prevents duplicate keywords.
2. **Search Keyword:** Performs an exact lookup of a word, updates the chronological history log, and increments the word's popularity counter on success.
3. **Delete Keyword:** Safely removes a word from the Trie and cleans up all redundant nodes up to the root to optimize memory usage.
4. **Prefix Search:** Queries and lists all keywords that start with a given search prefix, sorted alphabetically.
5. **Autocomplete Suggestions:** Displays keywords matching the prefix sorted primarily by search count (frequency/popularity) in descending order, and secondarily in alphabetical order.
6. **Display All Keywords:** Alphabetically lists all terms currently stored in the index.
7. **Count Total Keywords:** Computes the total number of words in the Trie recursively.
8. **View Search History (Recent Queries):** Displays the last 10 successful search queries entered during the session.
9. **View Most Frequently Searched Keywords:** Displays the most searched keywords ranked descending by search popularity.
10. **Clear Search History & Popularity:** Clears the recent searches log and optionally resets the popularity index of all keywords back to 1.
11. **Load Keywords from File:** Reads a dictionary file (e.g. `data/keywords.txt`) to seed the index.
12. **Save Keywords to File:** Saves the current search index back to a dictionary text file.
13. **Exit:** Safely destroys the Trie, deallocating all memory, and terminates.

---

## Folder Structure

The project has been structured according to standard professional C++ conventions:

```
SearchEngineAutocomplete/
│
├── include/                 # Header files (.h)
│   ├── Trie.h               # Interface definition for the Trie class
│   └── TrieNode.h           # Interface definition for the TrieNode class
│
├── src/                     # Source files (.cpp)
│   ├── main.cpp             # Interactive CLI driver program
│   ├── Trie.cpp             # Core algorithmic implementations
│   └── TrieNode.cpp         # Node constructors/destructors
│
├── data/                    # Storage and dictionary files
│   └── keywords.txt         # Lexicon containing initial keywords
│
├── docs/                    # Documentation
│   ├── README.md            # Project guide and overview
│   └── Project_Report.docx  # Detailed engineering project report
│
├── test/                    # Test suites
│   └── testcases.txt        # Detailed logs of 60 test cases
│
├── output/                  # Captures of terminal outputs and logs
│   └── outputs.txt          # Console session execution logs
│
├── screenshots/             # Output diagrams and execution captures
│
├── CMakeLists.txt           # Build configuration file for CMake
│   (Note: CMake is included for structure; g++ is recommended for building)
│
├── Makefile                 # Make automation file for GCC compiler
│├── LICENSE                  # MIT License
└── .gitignore               # Excludes build binaries and temporary files
```

---

## Trie Data Structure & Algorithms

### Trie Explanation

A **Trie** (or prefix tree) is a specialized search tree used to store associative arrays where keys are usually strings. Unlike binary search trees, no node in the tree stores the key associated with that node. Instead, its position in the tree defines the key with which it is associated.

```
          [Root]
         /   |   \
       'a'  'c'  'd'
       /     |     \
     'p'    'o'    'a'
     /       |      |
   'p'      'd'    't' (isEndOfWord = true, "dat")
   /         |      |
 'l'        'i'    'a'
 /           |      |
'e' (*)     'n'    'b'
             |      |
            'g'     'a'
             |      |
            's'(*) 's'
                    |
                   'e' (*)

(*) represents isEndOfWord = true. 
Stored words: "apple", "codings", "database" and "dat".
```

Each TrieNode contains:
- `data`: Char representation of the letter.
- `children[26]`: Array of pointers to child nodes, where index `0` represents 'a', `1` represents 'b', and so on.
- `isEndOfWord`: Boolean flag signifying if a valid word ends at the node.
- `searchCount`: Frequency count tracker.

---

## Complexity Analysis

Let $N$ be the total number of words in the Trie, $L$ be the length of the query string, and $K$ be the number of matching words for a prefix.

### Time Complexity

| Operation | Time Complexity | Rationale |
| :--- | :--- | :--- |
| **Insert Word** | $O(L)$ | Must traverse each character of the word exactly once to insert or find nodes. |
| **Search Word** | $O(L)$ | Must traverse each character of the word to verify path and endOfWord flag. |
| **Delete Word** | $O(L)$ | Reaches the end of the word ($O(L)$ steps) and backtracks recursively ($O(L)$ steps). |
| **Prefix Search** | $O(L + K \cdot M)$ | $O(L)$ steps to traverse the prefix, and $O(K \cdot M)$ to run DFS and retrieve $K$ words of max length $M$. |
| **Autocomplete** | $O(L + K \cdot M + K \log K)$ | $O(L + K \cdot M)$ to find completions and $O(K \log K)$ to sort the suggestions. |
| **Count Words** | $O(\text{Total Nodes})$ | Traverses all allocated nodes in the tree to count the flags. |

---

## Installation & Requirements

### System Requirements
- **OS:** Windows 10/11, macOS, or Linux.
- **Compiler:** GCC/g++ (supporting C++17) or MSVC.
- **Build Tools:** `make`.
- **Text Editor:** Visual Studio Code.

---

## Compilation & Build Systems

First, open a command prompt/terminal and navigate to the project directory:
```bash
cd c:/Users/ACER/Desktop/SearchEngineAutocomplete
```

### Direct g++ Compilation (Recommended)
You can compile the project directly using `g++` without any make/cmake files:
```bash
g++ src/*.cpp -Iinclude -std=c++17 -o SearchEngineAutocomplete.exe
```
This produces the warning-free executable `SearchEngineAutocomplete.exe` in your workspace.

### Makefile Compilation
If `make` is installed in your terminal's environment, run:
```bash
make
```
To clean build files:
```bash
make clean
```

---

## Execution & User Guide

To run the application, execute:
```bash
./SearchEngineAutocomplete.exe
```
On startup, the system automatically checks for the presence of `data/keywords.txt` and loads the initial lexicon.

### Console Menu Walkthrough
- Enter a menu choice (1 to 13) and press **Enter**.
- Enter values when prompted. The program normalizes string inputs (stripping punctuation/numbers, and converting to lowercase) to ensure compatibility.
- ANSI colors will display (green for successes, red for errors, cyan for layout boxes) on terminals that support virtual terminal sequences.

---

## Future Scope

- **Support for UTF-8 / Multilingual Inputs:** Transition from a fixed array of 26 pointers to an `std::unordered_map<char32_t, TrieNode*>` to support accents, numbers, spaces, and international alphabets.
- **Ternary Search Trees (TST):** Implement TST to decrease memory footprint from 26 pointers per node to exactly 3 pointers.
- **Fuzzy Matching / Levenshtein Distance:** Support spelling correction and fuzzy autocomplete suggestions for misspelled inputs.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
