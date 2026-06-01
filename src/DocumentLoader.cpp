#include "DocumentLoader.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

std::vector<Document> DocumentLoader::loadDocuments(const std::string& directoryPath) {
    std::vector<Document> documents;
    int nextId = 0;

    if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {
        std::cerr << "Directory not found: " << directoryPath << "\n";
        return documents;
    }

    for (const auto& entry : fs::directory_iterator(directoryPath)) {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".txt") continue;

        std::string content = readFile(entry.path().string());
        if (content.empty()) continue;

        Document doc;
        doc.id = nextId++;
        doc.filename = entry.path().filename().string();
        doc.content = content;
        documents.push_back(doc);
    }

    return documents;
}

std::string DocumentLoader::readFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return "";
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
