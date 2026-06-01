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
