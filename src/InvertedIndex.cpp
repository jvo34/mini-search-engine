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
