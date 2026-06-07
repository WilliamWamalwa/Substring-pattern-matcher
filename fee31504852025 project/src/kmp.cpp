#include "kmp.h"
#include <iostream>

std::vector<int> KMP::buildFailure(const std::string& pattern) {
    int m = (int)pattern.size();
    std::vector<int> fail(m, 0);
    int k = 0;
    for (int i = 1; i < m; ++i) {
        while (k > 0 && pattern[k] != pattern[i])
            k = fail[k - 1];
        if (pattern[k] == pattern[i])
            ++k;
        fail[i] = k;
    }
    return fail;
}

SearchResult KMP::search(const std::string& text, const std::string& pattern) {
    SearchResult result{};
    int n = (int)text.size();
    int m = (int)pattern.size();
    if (m == 0 || n == 0 || m > n) return result;

    std::vector<int> fail = buildFailure(pattern);
    int q = 0;

    for (int i = 0; i < n; ++i) {
        ++result.comparisons;
        while (q > 0 && pattern[q] != text[i]) {
            q = fail[q - 1];
            ++result.comparisons;
        }
        if (pattern[q] == text[i])
            ++q;
        if (q == m) {
            result.positions.push_back(i - m + 1);
            q = fail[q - 1];
        }
    }
    return result;
}

SearchResult StdSearch::search(const std::string& text, const std::string& pattern) {
    SearchResult result{};
    if (pattern.empty()) return result;

    size_t pos = 0;
    while ((pos = text.find(pattern, pos)) != std::string::npos) {
        result.positions.push_back((int)pos);
        ++pos;
    }
    result.comparisons = -1;  // not observable from std::find
    return result;
}