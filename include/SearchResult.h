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
