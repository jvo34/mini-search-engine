#pragma once
#include <string>
#include <vector>

struct Document {
    int id = 0;
    std::string filename;
    std::string content;
    std::vector<std::string> tokens;
    int totalTokenCount = 0;
};
