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
