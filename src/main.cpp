#include "DocumentLoader.h"
#include "SearchEngine.h"
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static void printMenu() {
    std::cout << "\n-----------------------------\n";
    std::cout << "What would you like to do?\n";
    std::cout << "  1 - Search for a keyword or phrase\n";
    std::cout << "  2 - Show index stats\n";
    std::cout << "  3 - Re-index documents\n";
    std::cout << "  4 - Exit\n";
    std::cout << "Enter a number (1-4): ";
}

static void printResults(const std::vector<SearchResult>& results) {
    if (results.empty()) {
        std::cout << "No results found.\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(results.size()); ++i) {
        const auto& r = results[i];
        std::cout << "\n[" << (i + 1) << "] " << r.filename
                  << "  (score: " << std::fixed << std::setprecision(4) << r.score << ")\n";
        std::cout << "    Terms: ";
        for (size_t j = 0; j < r.matchingTerms.size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << r.matchingTerms[j];
        }
        std::cout << "\n    " << r.snippet << "\n";
    }
}

static void printStats(const Stats& stats) {
    if (stats.documentCount == 0) {
        std::cout << "No documents indexed. Use option 1 first.\n";
        return;
    }
    std::cout << "\n--- Index Stats ---\n";
    std::cout << "Documents indexed:    " << stats.documentCount << "\n";
    std::cout << "Unique terms:         " << stats.uniqueTerms << "\n";
    std::cout << "Total tokens:         " << stats.totalTokens << "\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Avg document length:  " << stats.avgDocumentLength << " tokens\n";
    std::cout << "\nTop terms:\n";
    for (const auto& [term, count] : stats.topTerms) {
        std::cout << "  " << term << " (" << count << ")\n";
    }
}

int main() {
    // Support running from build/ subdirectory by checking one level up
    std::string documentsPath = "documents";
    if (!fs::exists(documentsPath)) {
        documentsPath = "../documents";
    }

    std::cout << "\n=============================\n";
    std::cout << "   Mini Search Engine\n";
    std::cout << "=============================\n";
    std::cout << "Indexes local .txt files and ranks results by TF-IDF relevance.\n\n";

    SearchEngine engine;
    DocumentLoader loader;

    // Auto-index on startup so users can search immediately
    std::cout << "Loading documents from '" << documentsPath << "'...\n";
    auto documents = loader.loadDocuments(documentsPath);
    if (documents.empty()) {
        std::cout << "No .txt files found in '" << documentsPath << "'. Add some and restart.\n";
    } else {
        engine.indexDocuments(documents);
        std::cout << "Ready! Indexed " << documents.size() << " documents.\n";
        std::cout << "Example searches: hockey  |  machine learning  |  electric vehicles  |  investing\n";
    }

    int choice = 0;
    while (choice != 4) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Please enter a number 1-4.\n";
            continue;
        }
        std::cin.ignore();

        switch (choice) {
            case 1: {
                std::cout << "Search query: ";
                std::string query;
                std::getline(std::cin, query);
                printResults(engine.search(query));
                break;
            }
            case 2:
                printStats(engine.getStats());
                break;
            case 3: {
                std::cout << "Re-indexing '" << documentsPath << "'...\n";
                auto docs = loader.loadDocuments(documentsPath);
                if (docs.empty()) {
                    std::cout << "No .txt files found.\n";
                } else {
                    engine.indexDocuments(docs);
                    std::cout << "Indexed " << docs.size() << " document(s).\n";
                }
                break;
            }
            case 4:
                break;
            default:
                std::cout << "Please enter a number 1-4.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
