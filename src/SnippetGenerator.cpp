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
