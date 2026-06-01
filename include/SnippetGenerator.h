#pragma once
#include "Document.h"
#include <string>
#include <vector>

class SnippetGenerator {
public:
    static std::string generateSnippet(const Document& document,
                                       const std::vector<std::string>& queryTerms);
};
