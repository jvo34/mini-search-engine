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
    double calculateTfIdf(const std::string& term, const Document& doc, int termFrequency) const;
};
