# Mini Search Engine Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a C++17 CLI search engine that indexes `.txt` files, builds an inverted index, ranks results with TF-IDF, and returns results with bracketed snippets.

**Architecture:** Static library `libsearchengine` contains all domain classes; `mini-search-engine` executable links against it. C++17 `std::filesystem` for directory traversal, STL containers throughout, no external dependencies for default build.

**Tech Stack:** C++17, CMake 3.14+, Standard Library only (GoogleTest optional, `BUILD_TESTS=OFF` by default)

---

## File Map

| File | Role |
|------|------|
| `CMakeLists.txt` | Build config, library + executable targets, optional test target |
| `include/Document.h` | Document data struct |
| `include/SearchResult.h` | SearchResult data struct |
| `include/TextProcessor.h` | TextProcessor class interface |
| `include/InvertedIndex.h` | Posting struct + InvertedIndex class interface |
| `include/DocumentLoader.h` | DocumentLoader class interface |
| `include/SnippetGenerator.h` | SnippetGenerator class interface |
| `include/SearchEngine.h` | Stats struct + SearchEngine class interface |
| `src/TextProcessor.cpp` | Normalize, tokenize, remove stop words |
| `src/InvertedIndex.cpp` | Posting list management, frequency queries |
| `src/DocumentLoader.cpp` | Directory scan, file reading |
| `src/SnippetGenerator.cpp` | Context window extraction, term bracketing |
| `src/SearchEngine.cpp` | Orchestration, TF-IDF scoring, stats |
| `src/main.cpp` | CLI menu loop |
| `documents/*.txt` | 8 sample documents |
| `README.md` | Portfolio README |
| `tests/TextProcessorTests.cpp` | GoogleTest assertions for TextProcessor |
| `tests/SearchEngineTests.cpp` | GoogleTest assertions for SearchEngine |

---

### Task 1: Project Scaffold

**Files:**
- Create: `CMakeLists.txt`
- Create: `src/`, `include/`, `documents/`, `tests/`, `build/` directories
- Create: stub `.cpp` files

- [ ] **Step 1: Create directory structure**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
mkdir -p src include documents tests build
```

- [ ] **Step 2: Write CMakeLists.txt**

```cmake
cmake_minimum_required(VERSION 3.14)
project(MiniSearchEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIB_SOURCES
    src/TextProcessor.cpp
    src/InvertedIndex.cpp
    src/DocumentLoader.cpp
    src/SnippetGenerator.cpp
    src/SearchEngine.cpp
)

add_library(searchengine STATIC ${LIB_SOURCES})
target_include_directories(searchengine PUBLIC include)

add_executable(mini-search-engine src/main.cpp)
target_link_libraries(mini-search-engine PRIVATE searchengine)

# To build tests: cmake -DBUILD_TESTS=ON .. (requires GoogleTest)
# macOS:  brew install googletest
# Ubuntu: sudo apt-get install libgtest-dev
option(BUILD_TESTS "Build GoogleTest unit tests" OFF)
if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()
    add_executable(run_tests
        tests/TextProcessorTests.cpp
        tests/SearchEngineTests.cpp
    )
    target_link_libraries(run_tests PRIVATE searchengine GTest::GTest GTest::Main)
    add_test(NAME all_tests COMMAND run_tests)
endif()
```

- [ ] **Step 3: Create empty stub source files**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
touch src/TextProcessor.cpp src/InvertedIndex.cpp src/DocumentLoader.cpp
touch src/SnippetGenerator.cpp src/SearchEngine.cpp src/main.cpp
```

- [ ] **Step 4: Verify CMake configures**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
cmake .. -DCMAKE_BUILD_TYPE=Release
```

Expected: output ending with `-- Build files have been written to: .../build`

- [ ] **Step 5: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add CMakeLists.txt src/ include/ documents/ tests/
git commit -m "feat: add project scaffold and CMakeLists.txt"
```

---

### Task 2: Data Struct Headers

**Files:**
- Create: `include/Document.h`
- Create: `include/SearchResult.h`

- [ ] **Step 1: Write include/Document.h**

```cpp
#pragma once
#include <string>
#include <vector>

struct Document {
    int id = 0;
    std::string filename;
    std::string content;
    std::vector<std::string> tokens;
    int totalTokenCount = 0;
};
```

- [ ] **Step 2: Write include/SearchResult.h**

```cpp
#pragma once
#include <string>
#include <vector>

struct SearchResult {
    int documentId = 0;
    std::string filename;
    double score = 0.0;
    std::vector<std::string> matchingTerms;
    std::string snippet;
};
```

- [ ] **Step 3: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/Document.h include/SearchResult.h
git commit -m "feat: add Document and SearchResult data structs"
```

---

### Task 3: TextProcessor

**Files:**
- Create: `include/TextProcessor.h`
- Modify: `src/TextProcessor.cpp`

- [ ] **Step 1: Write include/TextProcessor.h**

```cpp
#pragma once
#include <string>
#include <vector>

class TextProcessor {
public:
    static std::vector<std::string> process(const std::string& text);
    static std::string normalize(const std::string& text);
    static std::vector<std::string> tokenize(const std::string& text);
    static std::vector<std::string> removeStopWords(const std::vector<std::string>& tokens);
};
```

- [ ] **Step 2: Write src/TextProcessor.cpp**

```cpp
#include "TextProcessor.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <unordered_set>

static const std::unordered_set<std::string> STOP_WORDS = {
    "the", "and", "or", "of", "in", "to", "a", "an", "is", "it", "for", "with", "on", "by"
};

std::string TextProcessor::normalize(const std::string& text) {
    std::string result;
    result.reserve(text.size());
    for (char c : text) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            result += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        } else if (std::isspace(static_cast<unsigned char>(c))) {
            result += ' ';
        }
    }
    return result;
}

std::vector<std::string> TextProcessor::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::istringstream stream(text);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<std::string> TextProcessor::removeStopWords(const std::vector<std::string>& tokens) {
    std::vector<std::string> result;
    for (const auto& token : tokens) {
        if (STOP_WORDS.find(token) == STOP_WORDS.end()) {
            result.push_back(token);
        }
    }
    return result;
}

std::vector<std::string> TextProcessor::process(const std::string& text) {
    return removeStopWords(tokenize(normalize(text)));
}
```

- [ ] **Step 3: Build to verify compilation**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make searchengine 2>&1 | grep -E "error:|warning:|Linking|up to date"
```

Expected: `Linking CXX static library libsearchengine.a` or `up to date` — no errors.

- [ ] **Step 4: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/TextProcessor.h src/TextProcessor.cpp
git commit -m "feat: implement TextProcessor with normalize, tokenize, stop word removal"
```

---

### Task 4: InvertedIndex

**Files:**
- Create: `include/InvertedIndex.h`
- Modify: `src/InvertedIndex.cpp`

- [ ] **Step 1: Write include/InvertedIndex.h**

```cpp
#pragma once
#include "Document.h"
#include <string>
#include <unordered_map>
#include <vector>

struct Posting {
    int documentId = 0;
    int termFrequency = 0;
};

class InvertedIndex {
public:
    void addDocument(const Document& document);
    const std::vector<Posting>& getPostings(const std::string& term) const;
    int getDocumentFrequency(const std::string& term) const;
    int getVocabularySize() const;
    int getTotalDocuments() const;

private:
    std::unordered_map<std::string, std::vector<Posting>> index_;
    int totalDocuments_ = 0;
    static const std::vector<Posting> emptyPostings_;
};
```

- [ ] **Step 2: Write src/InvertedIndex.cpp**

```cpp
#include "InvertedIndex.h"
#include <unordered_map>

const std::vector<Posting> InvertedIndex::emptyPostings_;

void InvertedIndex::addDocument(const Document& document) {
    std::unordered_map<std::string, int> termCounts;
    for (const auto& token : document.tokens) {
        ++termCounts[token];
    }
    for (const auto& [term, count] : termCounts) {
        index_[term].push_back({document.id, count});
    }
    ++totalDocuments_;
}

const std::vector<Posting>& InvertedIndex::getPostings(const std::string& term) const {
    auto it = index_.find(term);
    if (it == index_.end()) {
        return emptyPostings_;
    }
    return it->second;
}

int InvertedIndex::getDocumentFrequency(const std::string& term) const {
    auto it = index_.find(term);
    return (it == index_.end()) ? 0 : static_cast<int>(it->second.size());
}

int InvertedIndex::getVocabularySize() const {
    return static_cast<int>(index_.size());
}

int InvertedIndex::getTotalDocuments() const {
    return totalDocuments_;
}
```

- [ ] **Step 3: Build to verify**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make searchengine 2>&1 | grep -E "error:|warning:|Linking|up to date"
```

Expected: No errors.

- [ ] **Step 4: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/InvertedIndex.h src/InvertedIndex.cpp
git commit -m "feat: implement InvertedIndex with unordered_map postings list and explicit Posting struct"
```

---

### Task 5: DocumentLoader

**Files:**
- Create: `include/DocumentLoader.h`
- Modify: `src/DocumentLoader.cpp`

- [ ] **Step 1: Write include/DocumentLoader.h**

```cpp
#pragma once
#include "Document.h"
#include <string>
#include <vector>

class DocumentLoader {
public:
    std::vector<Document> loadDocuments(const std::string& directoryPath);
    std::string readFile(const std::string& filePath);
};
```

- [ ] **Step 2: Write src/DocumentLoader.cpp**

```cpp
#include "DocumentLoader.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

std::vector<Document> DocumentLoader::loadDocuments(const std::string& directoryPath) {
    std::vector<Document> documents;
    int nextId = 0;

    if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {
        std::cerr << "Directory not found: " << directoryPath << "\n";
        return documents;
    }

    for (const auto& entry : fs::directory_iterator(directoryPath)) {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".txt") continue;

        std::string content = readFile(entry.path().string());
        if (content.empty()) continue;

        Document doc;
        doc.id = nextId++;
        doc.filename = entry.path().filename().string();
        doc.content = content;
        documents.push_back(doc);
    }

    return documents;
}

std::string DocumentLoader::readFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return "";
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
```

- [ ] **Step 3: Build to verify**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make searchengine 2>&1 | grep -E "error:|warning:|Linking|up to date"
```

Expected: No errors.

- [ ] **Step 4: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/DocumentLoader.h src/DocumentLoader.cpp
git commit -m "feat: implement DocumentLoader with std::filesystem directory scan"
```

---

### Task 6: SnippetGenerator

**Files:**
- Create: `include/SnippetGenerator.h`
- Modify: `src/SnippetGenerator.cpp`

- [ ] **Step 1: Write include/SnippetGenerator.h**

```cpp
#pragma once
#include "Document.h"
#include <string>
#include <vector>

class SnippetGenerator {
public:
    static std::string generateSnippet(const Document& document,
                                       const std::vector<std::string>& queryTerms);
};
```

- [ ] **Step 2: Write src/SnippetGenerator.cpp**

```cpp
#include "SnippetGenerator.h"
#include <algorithm>
#include <cctype>

std::string SnippetGenerator::generateSnippet(const Document& document,
                                               const std::vector<std::string>& queryTerms) {
    if (queryTerms.empty() || document.content.empty()) {
        return "";
    }

    std::string lowerContent = document.content;
    std::transform(lowerContent.begin(), lowerContent.end(), lowerContent.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    // Find the earliest occurrence of any query term
    size_t firstPos = std::string::npos;
    for (const auto& term : queryTerms) {
        size_t pos = lowerContent.find(term);
        if (pos != std::string::npos && (firstPos == std::string::npos || pos < firstPos)) {
            firstPos = pos;
        }
    }

    // Extract a ~150-char window centred on the first match
    size_t start = (firstPos != std::string::npos && firstPos > 50) ? firstPos - 50 : 0;
    size_t length = std::min<size_t>(150, document.content.size() - start);
    std::string window = document.content.substr(start, length);

    // Walk the window and wrap matched terms in [brackets]
    std::string result;
    result.reserve(window.size() + queryTerms.size() * 4);
    size_t i = 0;
    while (i < window.size()) {
        bool matched = false;
        for (const auto& term : queryTerms) {
            if (i + term.size() > window.size()) continue;
            std::string slice = window.substr(i, term.size());
            std::transform(slice.begin(), slice.end(), slice.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (slice == term) {
                result += '[';
                result += window.substr(i, term.size());
                result += ']';
                i += term.size();
                matched = true;
                break;
            }
        }
        if (!matched) {
            result += window[i++];
        }
    }

    return "\"..." + result + "...\"";
}
```

- [ ] **Step 3: Build to verify**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make searchengine 2>&1 | grep -E "error:|warning:|Linking|up to date"
```

Expected: No errors.

- [ ] **Step 4: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/SnippetGenerator.h src/SnippetGenerator.cpp
git commit -m "feat: implement SnippetGenerator with context window and term bracketing"
```

---

### Task 7: SearchEngine

**Files:**
- Create: `include/SearchEngine.h`
- Modify: `src/SearchEngine.cpp`

- [ ] **Step 1: Write include/SearchEngine.h**

```cpp
#pragma once
#include "Document.h"
#include "InvertedIndex.h"
#include "SearchResult.h"
#include <string>
#include <vector>

struct Stats {
    int documentCount = 0;
    int uniqueTerms = 0;
    int totalTokens = 0;
    double avgDocumentLength = 0.0;
    std::vector<std::pair<std::string, int>> topTerms;
};

class SearchEngine {
public:
    void indexDocuments(std::vector<Document>& documents);
    std::vector<SearchResult> search(const std::string& query) const;
    double calculateTfIdf(const std::string& term, int documentId) const;
    Stats getStats() const;

private:
    InvertedIndex index_;
    std::vector<Document> documents_;
    const Document* findDocument(int documentId) const;
};
```

- [ ] **Step 2: Write src/SearchEngine.cpp**

```cpp
#include "SearchEngine.h"
#include "SnippetGenerator.h"
#include "TextProcessor.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <unordered_map>

void SearchEngine::indexDocuments(std::vector<Document>& documents) {
    documents_.clear();
    index_ = InvertedIndex();

    for (auto& doc : documents) {
        doc.tokens = TextProcessor::process(doc.content);
        doc.totalTokenCount = static_cast<int>(doc.tokens.size());
        if (doc.tokens.empty()) continue;
        index_.addDocument(doc);
        documents_.push_back(doc);
    }
}

std::vector<SearchResult> SearchEngine::search(const std::string& query) const {
    if (index_.getTotalDocuments() == 0) {
        std::cout << "No documents indexed. Use option 1 first.\n";
        return {};
    }
    std::vector<std::string> queryTerms = TextProcessor::process(query);
    if (queryTerms.empty()) {
        std::cout << "Please enter a search term.\n";
        return {};
    }

    std::unordered_map<int, double> scores;
    std::unordered_map<int, std::vector<std::string>> matchingTermsMap;

    for (const auto& term : queryTerms) {
        const auto& postings = index_.getPostings(term);
        for (const auto& posting : postings) {
            scores[posting.documentId] += calculateTfIdf(term, posting.documentId);
            matchingTermsMap[posting.documentId].push_back(term);
        }
    }

    std::vector<SearchResult> results;
    results.reserve(scores.size());
    for (const auto& [docId, score] : scores) {
        const Document* doc = findDocument(docId);
        if (!doc) continue;
        SearchResult result;
        result.documentId = docId;
        result.filename = doc->filename;
        result.score = score;
        result.matchingTerms = matchingTermsMap[docId];
        result.snippet = SnippetGenerator::generateSnippet(*doc, queryTerms);
        results.push_back(std::move(result));
    }

    std::sort(results.begin(), results.end(),
              [](const SearchResult& a, const SearchResult& b) { return a.score > b.score; });
    return results;
}

double SearchEngine::calculateTfIdf(const std::string& term, int documentId) const {
    const Document* doc = findDocument(documentId);
    if (!doc || doc->totalTokenCount == 0) return 0.0;

    const auto& postings = index_.getPostings(term);
    int termFrequency = 0;
    for (const auto& posting : postings) {
        if (posting.documentId == documentId) {
            termFrequency = posting.termFrequency;
            break;
        }
    }

    double tf = static_cast<double>(termFrequency) / doc->totalTokenCount;
    int df = index_.getDocumentFrequency(term);
    int n = index_.getTotalDocuments();
    // Smoothed IDF prevents zero scores when a term appears in all documents
    double idf = std::log(static_cast<double>(1 + n) / (1 + df)) + 1.0;
    return tf * idf;
}

Stats SearchEngine::getStats() const {
    Stats stats;
    stats.documentCount = static_cast<int>(documents_.size());
    stats.uniqueTerms = index_.getVocabularySize();
    stats.totalTokens = 0;

    std::unordered_map<std::string, int> termCounts;
    for (const auto& doc : documents_) {
        stats.totalTokens += doc.totalTokenCount;
        for (const auto& token : doc.tokens) {
            ++termCounts[token];
        }
    }

    stats.avgDocumentLength = stats.documentCount > 0
        ? static_cast<double>(stats.totalTokens) / stats.documentCount
        : 0.0;

    std::vector<std::pair<std::string, int>> termVec(termCounts.begin(), termCounts.end());
    std::sort(termVec.begin(), termVec.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    int topN = std::min(10, static_cast<int>(termVec.size()));
    stats.topTerms.assign(termVec.begin(), termVec.begin() + topN);

    return stats;
}

const Document* SearchEngine::findDocument(int documentId) const {
    for (const auto& doc : documents_) {
        if (doc.id == documentId) return &doc;
    }
    return nullptr;
}
```

- [ ] **Step 3: Build the full library**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make searchengine 2>&1 | grep -E "error:|warning:|Linking|up to date"
```

Expected: `Linking CXX static library libsearchengine.a` — no errors.

- [ ] **Step 4: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add include/SearchEngine.h src/SearchEngine.cpp
git commit -m "feat: implement SearchEngine with smoothed TF-IDF scoring, edge case handling, and stats"
```

---

### Task 8: main.cpp + End-to-End Build

**Files:**
- Modify: `src/main.cpp`

- [ ] **Step 1: Write src/main.cpp**

```cpp
#include "DocumentLoader.h"
#include "SearchEngine.h"
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static void printMenu() {
    std::cout << "\nMini Search Engine\n";
    std::cout << "==================\n";
    std::cout << "1. Index documents\n";
    std::cout << "2. Search\n";
    std::cout << "3. Show index stats\n";
    std::cout << "4. Exit\n";
    std::cout << "Choice: ";
}

static void printResults(const std::vector<SearchResult>& results) {
    if (results.empty()) {
        std::cout << "No results found.\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(results.size()); ++i) {
        const auto& r = results[i];
        std::cout << "\n[" << (i + 1) << "] " << r.filename
                  << "  (score: " << std::fixed << std::setprecision(4) << r.score << ")\n";
        std::cout << "    Terms: ";
        for (size_t j = 0; j < r.matchingTerms.size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << r.matchingTerms[j];
        }
        std::cout << "\n    " << r.snippet << "\n";
    }
}

static void printStats(const Stats& stats) {
    if (stats.documentCount == 0) {
        std::cout << "No documents indexed. Use option 1 first.\n";
        return;
    }
    std::cout << "\n--- Index Stats ---\n";
    std::cout << "Documents indexed:    " << stats.documentCount << "\n";
    std::cout << "Unique terms:         " << stats.uniqueTerms << "\n";
    std::cout << "Total tokens:         " << stats.totalTokens << "\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Avg document length:  " << stats.avgDocumentLength << " tokens\n";
    std::cout << "\nTop terms:\n";
    for (const auto& [term, count] : stats.topTerms) {
        std::cout << "  " << term << " (" << count << ")\n";
    }
}

int main() {
    // Support running from build/ subdirectory by checking one level up
    std::string documentsPath = "documents";
    if (!fs::exists(documentsPath)) {
        documentsPath = "../documents";
    }

    SearchEngine engine;
    DocumentLoader loader;
    int choice = 0;

    while (choice != 4) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter 1-4.\n";
            continue;
        }
        std::cin.ignore();

        switch (choice) {
            case 1: {
                auto documents = loader.loadDocuments(documentsPath);
                if (documents.empty()) {
                    std::cout << "No .txt files found in '" << documentsPath << "'.\n";
                } else {
                    engine.indexDocuments(documents);
                    std::cout << "Indexed " << documents.size() << " document(s).\n";
                }
                break;
            }
            case 2: {
                std::cout << "Query: ";
                std::string query;
                std::getline(std::cin, query);
                printResults(engine.search(query));
                break;
            }
            case 3:
                printStats(engine.getStats());
                break;
            case 4:
                break;
            default:
                std::cout << "Invalid choice. Please enter 1-4.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
```

- [ ] **Step 2: Build the full executable**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine/build"
make mini-search-engine 2>&1
```

Expected: `Linking CXX executable mini-search-engine` — no errors.

- [ ] **Step 3: Smoke test with a temp document**

From the project root:
```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
echo "hockey team scored three goals in the championship game" > documents/temp_test.txt
./build/mini-search-engine
```

Enter `1` (index). Expected: `Indexed 1 document(s).`
Enter `2`, query `hockey`. Expected: `temp_test.txt` with score > 0.
Enter `4` to exit.

- [ ] **Step 4: Remove temp document**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
rm documents/temp_test.txt
```

- [ ] **Step 5: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add src/main.cpp
git commit -m "feat: implement CLI menu with index, search, stats, and graceful edge case handling"
```

---

### Task 9: Sample Documents

**Files:**
- Create: `documents/sports.txt`
- Create: `documents/technology.txt`
- Create: `documents/finance.txt`
- Create: `documents/travel.txt`
- Create: `documents/health.txt`
- Create: `documents/gaming.txt`
- Create: `documents/cars.txt`
- Create: `documents/cooking.txt`

- [ ] **Step 1: Write documents/sports.txt**

```
Hockey is one of the fastest sports in the world, requiring tremendous skill, speed, and teamwork.
Professional hockey teams compete in leagues around the globe, with the NHL being the premier league
in North America. Players train year-round to develop their skating, stick-handling, and shooting abilities.

Basketball dominates as another beloved sport, with the NBA showcasing incredible athletes who can
dribble, pass, and slam dunk with precision. Teams travel across the country competing for championships
in arenas packed with thousands of passionate fans.

Soccer, known as football in most countries, is the world's most popular sport. Nations compete fiercely
in tournaments like the World Cup, where legendary players such as strikers, midfielders, and goalkeepers
display their athleticism. Training camps focus on passing drills, defensive positioning, and set pieces.

Athletes across all sports follow rigorous training regimens that include strength conditioning, cardio,
and mental preparation. Championships are won not just by talent but by disciplined teamwork, strategic
coaching, and resilience under pressure.
```

- [ ] **Step 2: Write documents/technology.txt**

```
Artificial intelligence is transforming industries across the globe, enabling machines to perform tasks
that once required human intelligence. Machine learning algorithms analyze massive datasets to identify
patterns, make predictions, and automate complex decisions.

Software engineering has evolved dramatically over the past decade. Developers now use agile methodologies,
continuous integration pipelines, and cloud infrastructure to build scalable applications. Programming
languages like Python, Rust, and TypeScript dominate modern development workflows.

Cybersecurity remains a critical concern as organizations face increasing threats from hackers, ransomware,
and data breaches. Security engineers implement encryption, firewalls, and zero-trust architectures to
protect sensitive information and digital infrastructure.

Quantum computing represents the next frontier, promising to solve computational problems that are
impossible for classical computers. Researchers are developing quantum algorithms and error-correction
techniques that could revolutionize cryptography, drug discovery, and materials science.

Cloud platforms like AWS, Azure, and Google Cloud allow companies to deploy applications globally with
high availability. Containerization technologies such as Docker and Kubernetes make microservices
architectures practical and scalable for engineering teams worldwide.
```

- [ ] **Step 3: Write documents/finance.txt**

```
Stock markets around the world provide investors with opportunities to build wealth through equity
ownership in publicly traded companies. Trading volumes spike during earnings seasons when corporations
report quarterly revenue and profit figures that influence share prices significantly.

Investment strategies vary widely among portfolio managers. Growth investors focus on companies with
high revenue expansion rates, while value investors seek undervalued stocks trading below their intrinsic
worth. Dividend investing prioritizes regular income streams from established corporations.

The bond market offers lower-risk alternatives to equities, with government and corporate bonds providing
fixed interest payments. Central banks influence borrowing costs through monetary policy decisions that
affect inflation, employment, and economic growth.

Cryptocurrency markets have introduced new asset classes with Bitcoin and Ethereum attracting significant
institutional investment. Blockchain technology enables decentralized finance applications that allow
lending, borrowing, and trading without traditional intermediaries.

Risk management is fundamental to successful investing. Diversification across asset classes, geographies,
and sectors helps reduce portfolio volatility. Financial advisors recommend building emergency funds
before deploying capital into speculative assets.
```

- [ ] **Step 4: Write documents/travel.txt**

```
Traveling opens the mind to new cultures, cuisines, and perspectives that transform the way we see
the world. From the ancient ruins of Rome to the vibrant streets of Tokyo, every destination offers
unique experiences that enrich our understanding of humanity.

Adventure tourism has surged in popularity, with travelers seeking activities like mountain climbing,
whitewater rafting, scuba diving, and paragliding. National parks across continents attract millions
of visitors annually who come to experience pristine wilderness and extraordinary biodiversity.

Beach destinations remain perennial favorites for vacationers seeking relaxation. The Caribbean islands,
Mediterranean coastlines, and Southeast Asian shores offer crystal-clear waters, tropical landscapes,
and warm hospitality. Snorkeling over coral reefs and sailing between islands create unforgettable memories.

Cultural tourism immerses travelers in local traditions, festivals, and artistic heritage. Museums,
galleries, and historical monuments preserve the stories of civilizations across centuries. Street food
markets and cooking classes introduce visitors to authentic regional flavors and culinary traditions.

Budget travel has become more accessible through ride-sharing platforms, hostel networks, and flight
comparison tools. Solo travelers navigate foreign countries using translation apps and offline maps,
discovering hidden gems far from tourist-filled hotspots.
```

- [ ] **Step 5: Write documents/health.txt**

```
Nutrition plays a foundational role in maintaining physical and mental health. A balanced diet rich in
vegetables, fruits, whole grains, and lean proteins provides the essential vitamins and minerals the
body needs to function optimally. Reducing processed foods and excess sugar helps prevent chronic diseases.

Regular exercise is one of the most powerful tools for improving health outcomes. Cardiovascular workouts
like running, cycling, and swimming strengthen the heart and lungs, while resistance training builds
muscle mass and bone density. Even thirty minutes of moderate daily activity produces significant benefits.

Mental health deserves equal attention to physical wellness. Chronic stress, anxiety, and depression
affect millions of people worldwide and can manifest as physical symptoms if left unaddressed. Therapy,
mindfulness meditation, and social connection are evidence-based strategies for improving psychological wellbeing.

Sleep is often underestimated in its importance to health. Adults require seven to nine hours of quality
sleep each night for the body to repair tissues, consolidate memories, and regulate hormones. Sleep
deprivation impairs cognitive function, immune response, and emotional regulation.

Preventive healthcare reduces long-term medical costs and improves quality of life. Regular checkups,
vaccinations, dental cleanings, and health screenings catch problems early when treatment is most effective.
Staying hydrated, avoiding tobacco, and limiting alcohol consumption support long-term wellness.
```

- [ ] **Step 6: Write documents/gaming.txt**

```
Video games have evolved from simple pixelated entertainment into immersive experiences that rival
blockbuster films in production quality and storytelling depth. Modern gaming platforms including
PlayStation, Xbox, and PC deliver stunning graphics and complex narratives that captivate hundreds
of millions of players worldwide.

Esports has emerged as a legitimate competitive industry, with professional gamers earning substantial
salaries competing in tournaments for games like League of Legends, Valorant, and Counter-Strike.
Major esports events fill arenas and attract massive online viewership through streaming platforms.

Role-playing games captivate players with rich worlds, character progression systems, and branching
storylines. Open-world titles like The Witcher and Elden Ring allow explorers to spend hundreds of
hours uncovering secrets, completing quests, and battling challenging bosses.

Multiplayer gaming connects players across continents in cooperative and competitive experiences.
Online matchmaking systems pair players of similar skill levels for fair competition. Voice chat and
social features transform games into community platforms where friendships form across borders.

Indie game developers have thrived in the digital distribution era, releasing creative titles that
compete with major studio productions. Games like Hollow Knight, Hades, and Celeste demonstrate that
small teams can produce deeply satisfying gameplay experiences with limited budgets.
```

- [ ] **Step 7: Write documents/cars.txt**

```
Electric vehicles are reshaping the automotive industry as manufacturers race to develop battery
technology that provides greater range, faster charging, and lower costs. Tesla pioneered mainstream
electric car adoption, but traditional automakers like Ford, General Motors, and Volkswagen have
launched competitive EV lineups to capture growing market demand.

Internal combustion engines have powered vehicles for over a century, with engineers continuously
improving horsepower, fuel efficiency, and emissions performance. Turbocharged engines extract more
power from smaller displacements, while hybrid powertrains combine gasoline and electric motors
for improved economy in urban driving conditions.

Autonomous driving technology is advancing rapidly, with sensors, cameras, and machine learning
algorithms enabling vehicles to navigate roads with minimal human input. Self-driving capabilities
range from adaptive cruise control and lane assistance to fully autonomous systems being tested
in controlled environments.

Sports cars represent engineering excellence, combining lightweight chassis, aerodynamic bodywork,
and powerful engines to achieve extraordinary performance. Brands like Ferrari, Porsche, and Lamborghini
produce vehicles that deliver exhilarating driving experiences on both tracks and public roads.

Car maintenance extends vehicle lifespan and ensures safe operation. Regular oil changes, tire rotations,
brake inspections, and fluid checks prevent mechanical failures. Understanding dashboard warning lights
and following manufacturer service schedules saves drivers from costly repairs.
```

- [ ] **Step 8: Write documents/cooking.txt**

```
Cooking is both an art and a science, combining creativity with precise technique to transform raw
ingredients into satisfying meals. Understanding fundamental methods like roasting, braising, sauteing,
and baking gives home cooks the confidence to experiment with diverse recipes and cuisines.

Italian cuisine celebrates simplicity, using high-quality ingredients like fresh pasta, ripe tomatoes,
extra virgin olive oil, and aged cheeses to create iconic dishes. Perfecting risotto requires patience,
as constant stirring releases starches from arborio rice to create a creamy, velvety texture.

Baking demands precision that cooking on the stovetop does not. Bread recipes require exact flour-to-water
ratios, proper yeast activation, and careful monitoring of fermentation and proofing times. The reward
is a golden loaf with crackling crust and tender interior straight from the oven.

Spices and herbs transform ordinary dishes into extraordinary culinary experiences. Cumin, coriander,
turmeric, and chili peppers define the bold flavors of Indian and Middle Eastern cuisine. Fresh basil,
thyme, rosemary, and tarragon bring brightness to European dishes and sauces.

Meal preparation strategies help busy people maintain nutritious diets throughout the week. Batch
cooking grains, proteins, and roasted vegetables on weekends makes assembling balanced weekday meals
quick and effortless. Proper knife skills, mise en place organization, and understanding flavor
pairing principles elevate cooking from chore to creative expression.
```

- [ ] **Step 9: Build and run full end-to-end test**

From the project root:
```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
./build/mini-search-engine
```

Enter `1` (index). Expected: `Indexed 8 document(s).`
Enter `2`, query `machine learning algorithms`. Expected: technology.txt ranked first.
Enter `2`, query `hockey championship`. Expected: sports.txt ranked first.
Enter `2`, query `electric vehicles battery`. Expected: cars.txt ranked first.
Enter `3`. Expected: 8 documents, unique terms > 200, top terms listed.
Enter `4`. Expected: `Goodbye!`

- [ ] **Step 10: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add documents/
git commit -m "feat: add 8 sample documents across sports, tech, finance, travel, health, gaming, cars, cooking"
```

---

### Task 10: README

**Files:**
- Create: `README.md`

- [ ] **Step 1: Write README.md**

```markdown
# Mini Search Engine

A command-line search engine written in C++17 that indexes local text documents and returns ranked search results using TF-IDF scoring.

---

## Features

- Indexes `.txt` files from a local `documents/` folder
- Inverted index built with `unordered_map` for O(1) term lookup
- TF-IDF ranking with smoothed IDF to handle common-term edge cases
- Text processing pipeline: lowercase → punctuation removal → tokenization → stop word filtering
- Contextual snippets with matched terms highlighted in `[brackets]`
- Interactive CLI with index, search, stats, and exit options
- Index statistics: document count, vocabulary size, total tokens, top terms, average document length

---

## Tech Stack

- **Language:** C++17
- **Build System:** CMake 3.14+
- **Dependencies:** Standard Library only (GoogleTest optional for tests)
- **Key STL containers:** `unordered_map`, `vector`, `string`, `filesystem`

---

## Build

```bash
git clone <repo-url>
cd mini-search-engine
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
```

---

## Run

From the project root directory:

```bash
./build/mini-search-engine
```

---

## Example Session

```
Mini Search Engine
==================
1. Index documents
2. Search
3. Show index stats
4. Exit
Choice: 1
Indexed 8 document(s).

Choice: 2
Query: electric vehicles battery
[1] cars.txt  (score: 0.0621)
    Terms: electric, vehicles, battery
    "...Electric [vehicles] are reshaping the automotive industry as manufacturers race to develop [battery]..."

Choice: 3
--- Index Stats ---
Documents indexed:    8
Unique terms:         412
Total tokens:         2847
Avg document length:  355.9 tokens

Top terms:
  players (12)
  cooking (8)
  ...

Choice: 4
Goodbye!
```

---

## Architecture

```
mini-search-engine/
├── include/              # Class interfaces and data structs
│   ├── Document.h        # id, filename, content, tokens, totalTokenCount
│   ├── SearchResult.h    # documentId, filename, score, matchingTerms, snippet
│   ├── InvertedIndex.h   # Posting struct + unordered_map-based index
│   ├── TextProcessor.h   # Static text normalization and tokenization
│   ├── DocumentLoader.h  # std::filesystem directory scan and file I/O
│   ├── SnippetGenerator.h# Contextual snippet extraction with bracket highlighting
│   └── SearchEngine.h    # Orchestrator + Stats struct
├── src/
│   ├── main.cpp          # CLI menu loop
│   └── *.cpp             # One implementation file per class
├── documents/            # Sample .txt files for indexing
└── tests/                # Optional GoogleTest unit tests
```

---

## TF-IDF Explained

**Term Frequency (TF):** How often a term appears in a document, normalized by document length.

```
tf = termFrequency / totalTokensInDocument
```

**Inverse Document Frequency (IDF):** Penalizes terms common across many documents. Smoothed to prevent zero scores when a term appears in every document.

```
idf = log( (1 + totalDocuments) / (1 + documentsContainingTerm) ) + 1
```

**Final Score:**

```
score = Σ tf(t, doc) * idf(t)   for each query term t
```

---

## Running Tests (Optional)

Requires GoogleTest installed (`brew install googletest` on macOS):

```bash
cd build
cmake .. -DBUILD_TESTS=ON
make
./run_tests
```

---

## Project Structure

```
mini-search-engine/
  CMakeLists.txt
  README.md
  documents/       sports.txt  technology.txt  finance.txt  travel.txt
                   health.txt  gaming.txt      cars.txt     cooking.txt
  src/             main.cpp  TextProcessor.cpp  InvertedIndex.cpp
                   DocumentLoader.cpp  SnippetGenerator.cpp  SearchEngine.cpp
  include/         Document.h  SearchResult.h  TextProcessor.h
                   InvertedIndex.h  DocumentLoader.h  SnippetGenerator.h  SearchEngine.h
  tests/           TextProcessorTests.cpp  SearchEngineTests.cpp
```

---

## Future Improvements

- Phrase search (`"exact phrase"`)
- Boolean queries (`hockey AND team NOT soccer`)
- Fuzzy matching for typos
- Stemming / lemmatization
- Persistent index storage to disk
- Multithreaded document indexing
- Web crawler as document source
- Full GoogleTest test suite
- REST API or web interface
```

- [ ] **Step 2: Commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add README.md
git commit -m "docs: add professional README with build instructions, architecture, and TF-IDF explanation"
```

---

### Task 11: GoogleTest Tests

**Files:**
- Modify: `tests/TextProcessorTests.cpp`
- Modify: `tests/SearchEngineTests.cpp`

- [ ] **Step 1: Write tests/TextProcessorTests.cpp**

```cpp
#include <gtest/gtest.h>
#include "TextProcessor.h"

TEST(TextProcessorTest, LowercasesAndStripsPunctuation) {
    auto tokens = TextProcessor::process("Hello, World!");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0], "hello");
    EXPECT_EQ(tokens[1], "world");
}

TEST(TextProcessorTest, RemovesAllStopWords) {
    auto tokens = TextProcessor::process("the and or of in to a an is it for with on by");
    EXPECT_TRUE(tokens.empty());
}

TEST(TextProcessorTest, ReturnsEmptyVectorForEmptyInput) {
    EXPECT_TRUE(TextProcessor::process("").empty());
    EXPECT_TRUE(TextProcessor::process("   ").empty());
}

TEST(TextProcessorTest, TokenizesMultiWordString) {
    auto tokens = TextProcessor::process("quick brown fox");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0], "quick");
    EXPECT_EQ(tokens[1], "brown");
    EXPECT_EQ(tokens[2], "fox");
}
```

- [ ] **Step 2: Write tests/SearchEngineTests.cpp**

```cpp
#include <gtest/gtest.h>
#include <sstream>
#include "Document.h"
#include "SearchEngine.h"

// RAII guard that redirects cout to a sink for the duration of its lifetime
struct SuppressOutput {
    std::ostringstream sink;
    std::streambuf* saved;
    SuppressOutput() : saved(std::cout.rdbuf(sink.rdbuf())) {}
    ~SuppressOutput() { std::cout.rdbuf(saved); }
};

TEST(SearchEngineTest, SearchBeforeIndexingReturnsEmpty) {
    SearchEngine engine;
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("hockey").empty());
}

TEST(SearchEngineTest, EmptyQueryReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("").empty());
}

TEST(SearchEngineTest, QueryWithOnlyStopWordsReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("the and or").empty());
}

TEST(SearchEngineTest, NoMatchingTermsReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    EXPECT_TRUE(engine.search("cooking recipes pasta").empty());
}

TEST(SearchEngineTest, TfIdfScoreIsPositiveForKnownTerm) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey hockey hockey team scored goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    auto results = engine.search("hockey");
    ASSERT_FALSE(results.empty());
    EXPECT_GT(results[0].score, 0.0);
    EXPECT_EQ(results[0].filename, "test.txt");
}
```

- [ ] **Step 3: Commit test files**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add tests/TextProcessorTests.cpp tests/SearchEngineTests.cpp
git commit -m "test: add GoogleTest unit tests for TextProcessor and SearchEngine"
```

---

### Task 12: Final Clean Build and Verification

- [ ] **Step 1: Full clean build from scratch**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
rm -rf build && mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
```

Expected: Zero errors, zero warnings, `mini-search-engine` binary produced.

- [ ] **Step 2: Run full end-to-end verification**

From the project root, run `./build/mini-search-engine` and verify:

| Input | Expected output |
|-------|----------------|
| `1` | `Indexed 8 document(s).` |
| `2`, query `machine learning algorithms` | technology.txt ranked first |
| `2`, query `hockey championship` | sports.txt ranked first |
| `2`, query `electric vehicles battery` | cars.txt ranked first |
| `2`, query `` (empty enter) | `Please enter a search term.` |
| `2` before indexing (fresh run) | `No documents indexed. Use option 1 first.` |
| `3` | 8 documents, unique terms > 200 |
| `4` | `Goodbye!` |

- [ ] **Step 3: Final commit**

```bash
cd "/Users/juliavolpe/Desktop/Work Shit/Personal Github/mini-search-engine"
git add -A
git commit -m "feat: complete Mini Search Engine MVP — inverted index, TF-IDF ranking, CLI, sample docs, tests"
```
