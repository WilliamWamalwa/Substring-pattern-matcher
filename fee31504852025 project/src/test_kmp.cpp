#include <cassert>
#include <iostream>
#include <string>
#include "kmp.h"

static void expect_pos(const SearchResult& r, std::initializer_list<int> expected) {
    assert(r.positions.size() == expected.size());
    int i = 0;
    for (int e : expected) assert(r.positions[i++] == e);
}

void test_failure_function() {
    auto f = KMP::buildFailure("abab");
    assert(f[0]==0 && f[1]==0 && f[2]==1 && f[3]==2);
    assert((KMP::buildFailure("aabaa") == std::vector<int>{0,1,0,1,2}));
    std::cout << "[PASS] failure function\n";
}
void test_single_match() {
    expect_pos(KMP::search("hello world", "world"), {6});
    std::cout << "[PASS] single match\n";
}
void test_multiple_matches() {
    expect_pos(KMP::search("ababab", "ab"), {0,2,4});
    std::cout << "[PASS] multiple matches\n";
}
void test_no_match() {
    auto r = KMP::search("hello", "xyz");
    assert(r.positions.empty() && r.comparisons > 0);
    std::cout << "[PASS] no match\n";
}
void test_empty_pattern() {
    assert(KMP::search("hello", "").positions.empty());
    std::cout << "[PASS] empty pattern\n";
}
void test_empty_text() {
    assert(KMP::search("", "ab").positions.empty());
    std::cout << "[PASS] empty text\n";
}
void test_overlapping() {
    expect_pos(KMP::search("aaaaa", "aaa"), {0,1,2});
    std::cout << "[PASS] overlapping matches\n";
}
void test_std_agrees_with_kmp() {
    std::string t = "the cat sat on the mat near the bat";
    auto k = KMP::search(t, "at");
    auto s = StdSearch::search(t, "at");
    assert(k.positions == s.positions);
    std::cout << "[PASS] std::find agrees with KMP\n";
}
void test_stress() {
    std::string text(10000, 'a');
    auto k = KMP::search(text, "aaab");
    assert(k.positions.empty());
    assert(k.comparisons <= 20000);
    std::cout << "[PASS] stress: KMP comparisons = " << k.comparisons << "\n";
}

int main() {
    std::cout << "===== Unit Tests: Project 12 =====\n\n";
    test_failure_function();
    test_single_match();
    test_multiple_matches();
    test_no_match();
    test_empty_pattern();
    test_empty_text();
    test_overlapping();
    test_std_agrees_with_kmp();
    test_stress();
    std::cout << "\nAll 9 tests passed!\n";
    return 0;
}