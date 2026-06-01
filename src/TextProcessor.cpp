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
