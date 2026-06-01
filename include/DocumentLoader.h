#pragma once
#include "Document.h"
#include <string>
#include <vector>

class DocumentLoader {
public:
    std::vector<Document> loadDocuments(const std::string& directoryPath);
    std::string readFile(const std::string& filePath);
};
