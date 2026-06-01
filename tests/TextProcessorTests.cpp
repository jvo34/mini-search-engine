#include <gtest/gtest.h>
#include "TextProcessor.h"

TEST(TextProcessorTest, LowercasesAndStripsPunctuation) {
    auto tokens = TextProcessor::process("Hello, World!");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0], "hello");
    EXPECT_EQ(tokens[1], "world");
}

TEST(TextProcessorTest, RemovesAllStopWords) {
    auto tokens = TextProcessor::process("the and or of in to a an is it for with on by");
    EXPECT_TRUE(tokens.empty());
}

TEST(TextProcessorTest, ReturnsEmptyVectorForEmptyInput) {
    EXPECT_TRUE(TextProcessor::process("").empty());
    EXPECT_TRUE(TextProcessor::process("   ").empty());
}

TEST(TextProcessorTest, TokenizesMultiWordString) {
    auto tokens = TextProcessor::process("quick brown fox");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0], "quick");
    EXPECT_EQ(tokens[1], "brown");
    EXPECT_EQ(tokens[2], "fox");
}
