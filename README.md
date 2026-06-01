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
