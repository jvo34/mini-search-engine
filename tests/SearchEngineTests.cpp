#include <gtest/gtest.h>
#include <sstream>
#include "Document.h"
#include "SearchEngine.h"

// RAII guard that redirects cout to a sink for the duration of its lifetime
struct SuppressOutput {
    std::ostringstream sink;
    std::streambuf* saved;
    SuppressOutput() : saved(std::cout.rdbuf(sink.rdbuf())) {}
    ~SuppressOutput() { std::cout.rdbuf(saved); }
};

TEST(SearchEngineTest, SearchBeforeIndexingReturnsEmpty) {
    SearchEngine engine;
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("hockey").empty());
}

TEST(SearchEngineTest, EmptyQueryReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("").empty());
}

TEST(SearchEngineTest, QueryWithOnlyStopWordsReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    SuppressOutput guard;
    EXPECT_TRUE(engine.search("the and or").empty());
}

TEST(SearchEngineTest, NoMatchingTermsReturnsEmpty) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey team scored three goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    EXPECT_TRUE(engine.search("cooking recipes pasta").empty());
}

TEST(SearchEngineTest, TfIdfScoreIsPositiveForKnownTerm) {
    SearchEngine engine;
    Document doc{0, "test.txt", "hockey hockey hockey team scored goals", {}, 0};
    std::vector<Document> docs = {doc};
    engine.indexDocuments(docs);
    auto results = engine.search("hockey");
    ASSERT_FALSE(results.empty());
    EXPECT_GT(results[0].score, 0.0);
    EXPECT_EQ(results[0].filename, "test.txt");
}
