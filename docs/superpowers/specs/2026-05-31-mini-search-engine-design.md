# Mini Search Engine — Design Spec

**Date:** 2026-05-31  
**Status:** Approved

---

## Overview

A command-line C++17 application that indexes local `.txt` files, builds an inverted index, ranks results with TF-IDF, and returns search results with snippets. Intended as a portfolio project demonstrating C++ fundamentals, STL data structures, text processing, and clean modular architecture.

---

## Architecture

**Pattern:** Static library + executable.

- `libsearchengine` — built from all domain classes in `src/` and `include/`
- `mini-search-engine` — thin executable in `src/main.cpp` that links against `libsearchengine`
- `tests/` — optional GoogleTest stubs, enabled with `-DBUILD_TESTS=ON`, off by default so the project builds with no external dependencies

---

## Components

### Document (`Document.h`)
Data struct. No behavior.

```
int id
string filename
string content
vector<string> tokens
int totalTokenCount   // set after TextProcessor::process(); used for TF = termFreq / totalTokenCount
```

### SearchResult (`SearchResult.h`)
Standalone result struct. No behavior.

```
int documentId
string filename
double score
vector<string> matchingTerms
string snippet
```

### Posting (`InvertedIndex.h`, inner struct)
Explicit named struct, not a pair.

```
int documentId
int termFrequency
```

### DocumentLoader (`DocumentLoader.h/.cpp`)
- `loadDocuments(path) -> vector<Document>` — scans directory with `std::filesystem`, reads `.txt` files only, skips empty files and unsupported extensions
- `readFile(path) -> string` — reads raw file content

### TextProcessor (`TextProcessor.h/.cpp`)
Pure functions, no side effects on Documents.

- `process(text) -> vector<string>` — runs the full pipeline: lowercase → strip punctuation → tokenize → remove stop words
- `normalize(text) -> string` — lowercase + punctuation removal
- `tokenize(text) -> vector<string>` — split on whitespace
- `removeStopWords(tokens) -> vector<string>` — filters the 14 configured stop words

Stop words: `the, and, or, of, in, to, a, an, is, it, for, with, on, by`

### InvertedIndex (`InvertedIndex.h/.cpp`)
Core data structure.

```
unordered_map<string, vector<Posting>> index_
int totalDocuments_
```

- `addDocument(document)` — iterates tokens, counts term frequency per document, upserts into index_
- `getPostings(term) -> const vector<Posting>&` — returns posting list for term
- `getDocumentFrequency(term) -> int` — number of documents containing term
- `getVocabularySize() -> int` — unique term count
- `getTotalDocuments() -> int`

### SearchEngine (`SearchEngine.h/.cpp`)
Orchestrator. Owns the index.

- `indexDocuments(documents)` — calls `TextProcessor::process()`, sets `tokens` and `totalTokenCount` on each Document, feeds into InvertedIndex; stores documents internally for snippet and stats access
- `search(query) -> vector<SearchResult>` — processes query terms, scores matching documents with TF-IDF, returns results sorted descending by score
- `calculateTfIdf(term, documentId) -> double` — `tf = termFreq / totalTokenCount`, smoothed `idf = log((1 + totalDocs) / (1 + docsContainingTerm)) + 1`
- `getStats() -> Stats` — returns a simple struct with: `int documentCount`, `int uniqueTerms`, `int totalTokens`, `double avgDocumentLength`, `vector<pair<string,int>> topTerms` (top 10 by frequency)

### SnippetGenerator (`SnippetGenerator.h/.cpp`)
Stateless utility.

- `generateSnippet(document, queryTerms) -> string` — finds first occurrence of any query term in `document.content`, returns ~150 chars of surrounding context with matched terms wrapped in `[brackets]`

---

## Data Flow

```
DocumentLoader::loadDocuments()
  → vector<Document> (content set, tokens empty)
  → SearchEngine::indexDocuments()
      → TextProcessor::process(doc.content) → tokens
      → doc.tokens = tokens; doc.totalTokenCount = tokens.size()
      → InvertedIndex::addDocument(doc)

User query string
  → SearchEngine::search(query)
      → TextProcessor::process(query) → queryTerms
      → for each term: InvertedIndex::getPostings(term)
      → score each candidate document: sum(tf * idf per term)
      → SnippetGenerator::generateSnippet(doc, queryTerms) per result
      → return vector<SearchResult> sorted by score desc
```

---

## TF-IDF Formula

Smoothed to avoid division-by-zero and prevent zero scores when a term appears in all documents:

```
tf(term, doc)  = termFrequency / doc.totalTokenCount
idf(term)      = log( (1 + totalDocuments) / (1 + documentsContainingTerm) ) + 1
score(doc)     = Σ tf(t, doc) * idf(t)  for each query term t
```

---

## CLI Menu

```
Mini Search Engine
==================
1. Index documents
2. Search
3. Show index stats
4. Exit
```

Search output per result:
```
[1] sports.txt  (score: 0.4231)
    Terms: hockey, team
    "...the [hockey] [team] practiced breakout passing..."
```

Stats output:
- Documents indexed
- Unique terms
- Total tokens
- Average document length (tokens)
- Top 10 most frequent terms

---

## Project Structure

```
mini-search-engine/
  CMakeLists.txt
  README.md
  documents/
    sports.txt
    technology.txt
    finance.txt
    travel.txt
    health.txt
    gaming.txt
    cars.txt
    cooking.txt
  src/
    main.cpp
    Document.cpp          (minimal — struct may be header-only)
    DocumentLoader.cpp
    TextProcessor.cpp
    InvertedIndex.cpp
    SearchEngine.cpp
    SnippetGenerator.cpp
  include/
    Document.h
    SearchResult.h
    DocumentLoader.h
    TextProcessor.h
    InvertedIndex.h
    SearchEngine.h
    SnippetGenerator.h
  tests/
    TextProcessorTests.cpp
    SearchEngineTests.cpp
  docs/
    superpowers/specs/2026-05-31-mini-search-engine-design.md
```

---

## CMake

- C++17 standard
- Build `libsearchengine` as STATIC from all `src/*.cpp` except `main.cpp`
- Build `mini-search-engine` executable, link `libsearchengine`
- `option(BUILD_TESTS "Build GoogleTest unit tests" OFF)` — when ON, finds GTest and builds test target
- Include dirs: `include/`

---

## Sample Documents

8 `.txt` files covering: sports, technology, finance, travel, health, gaming, cars, cooking.  
Each ~150–300 words, natural prose, multiple topic keywords for meaningful search results.

---

## Edge Case Handling

- **Empty query** — `search()` prints "Please enter a search term." and returns empty results
- **Search before indexing** — `search()` detects empty index and prints "No documents indexed. Use option 1 first." and returns empty results
- **Empty documents** — `DocumentLoader` skips files with no content after reading; does not add to document list
- **Document with no tokens after processing** — `SearchEngine::indexDocuments()` skips adding it to the index (stop-word-only files won't pollute stats)
- **Term not in index** — `InvertedIndex::getPostings()` returns an empty vector; no crash

---

## Code Quality

- C++17 throughout (`std::filesystem`, structured bindings)
- `const` correctness on all getters and read-only parameters
- Pass by `const reference` for strings and containers
- No raw pointers — standard containers only
- Single-responsibility per class
- Comments only where logic is non-obvious (TF-IDF formula, snippet extraction window)

---

## Tests (Optional)

Enabled with `cmake -DBUILD_TESTS=ON ..`. Requires GoogleTest installed.

`TextProcessorTests.cpp` — real assertions covering:
- `process()` lowercases and strips punctuation
- `process()` removes all 14 stop words
- `process()` returns empty vector for empty/whitespace-only input
- `process()` tokenizes multi-word strings correctly

`SearchEngineTests.cpp` — real assertions covering:
- `search()` returns empty results when called before `indexDocuments()`
- `search()` with empty query string returns empty results with a clear message
- `search()` against documents with no matching terms returns empty results
- TF-IDF score is positive for a known term in a known document

---

## Future Improvements

Phrase search, boolean queries, fuzzy search, stemming/lemmatization, web crawler input, persistent index, multithreaded indexing, full GoogleTest suite, GUI or web API.
