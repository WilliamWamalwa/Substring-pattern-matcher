#pragma once
#include <string>
#include <vector>

struct SearchResult {
    std::vector<int> positions;  // 0-based start indices of matches
    long long comparisons;        // character comparisons (-1 if not observable)
};

class KMP {
public:
    static std::vector<int> buildFailure(const std::string& pattern);
    static SearchResult search(const std::string& text, const std::string& pattern);
};

class StdSearch {
public:
    static SearchResult search(const std::string& text, const std::string& pattern);
};