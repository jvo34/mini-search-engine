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
