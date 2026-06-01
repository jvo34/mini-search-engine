#include "DocumentLoader.h"
#include "SearchEngine.h"
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static void printMenu(bool indexed) {
    std::cout << "\nMini Search Engine\n";
    std::cout << "==================\n";
    if (!indexed) {
        std::cout << "  Tip: Start with option 1 to load the documents folder.\n";
    }
    std::cout << "1. Index documents  -- scan the documents/ folder and build the search index\n";
    std::cout << "2. Search           -- find documents by keyword or phrase\n";
    std::cout << "3. Show index stats -- vocabulary size, top terms, document count\n";
    std::cout << "4. Exit\n";
    std::cout << "Choice: ";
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

    std::cout << "\nWelcome to Mini Search Engine!\n";
    std::cout << "Searches " << documentsPath << "/ for .txt files and ranks results by TF-IDF.\n";
    std::cout << "Type one or more keywords to search (e.g. \"hockey\", \"electric vehicles\", \"machine learning\").\n";

    SearchEngine engine;
    DocumentLoader loader;
    bool indexed = false;
    int choice = 0;

    while (choice != 4) {
        printMenu(indexed);
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter 1-4.\n";
            continue;
        }
        std::cin.ignore();

        switch (choice) {
            case 1: {
                auto documents = loader.loadDocuments(documentsPath);
                if (documents.empty()) {
                    std::cout << "No .txt files found in '" << documentsPath << "'.\n";
                } else {
                    engine.indexDocuments(documents);
                    indexed = true;
                    std::cout << "Indexed " << documents.size() << " document(s). Ready to search!\n";
                    std::cout << "Try searching for: hockey, machine learning, electric vehicles, cooking, investing\n";
                }
                break;
            }
            case 2: {
                std::cout << "Enter keywords to search (e.g. \"hockey\" or \"electric vehicles battery\"): ";
                std::string query;
                std::getline(std::cin, query);
                printResults(engine.search(query));
                break;
            }
            case 3:
                printStats(engine.getStats());
                break;
            case 4:
                break;
            default:
                std::cout << "Invalid choice. Please enter 1-4.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
