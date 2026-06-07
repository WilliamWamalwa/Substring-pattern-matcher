
#include <string>
#include <chrono>
#include <iomanip>
#include "kmp.h"
#include <iostream>

using Clock = std::chrono::high_resolution_clock;

std::string generateText(int size) {
    std::string t(size, 'a');
    for (int i = 0; i < size; i += 3) t[i] = 'b';
    for (int i = 0; i < size; i += 7) t[i] = 'c';
    return t;
}

template<typename Fn>
double timeMs(Fn fn) {
    auto t0 = Clock::now();
    fn();
    auto t1 = Clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

void runBenchmark(const std::string& text, const std::string& pattern, const std::string& label) {
    std::cout << "\n=== " << label << " ===\n";
    std::cout << "  Text length : " << text.size() << " chars\n";
    std::cout << "  Pattern     : \"" << pattern << "\"\n\n";
    std::cout << std::left  << std::setw(12) << "Algorithm"
              << std::right << std::setw(14) << "Comparisons"
              << std::setw(12) << "Time(ms)"
              << std::setw(10) << "Matches" << "\n";
    std::cout << std::string(48, '-') << "\n";

    SearchResult kmpRes, stdRes;
    double kmpMs = timeMs([&] { kmpRes = KMP::search(text, pattern); });
    double stdMs = timeMs([&] { stdRes = StdSearch::search(text, pattern); });

    std::cout << std::left  << std::setw(12) << "KMP"
              << std::right << std::setw(14) << kmpRes.comparisons
              << std::setw(12) << std::fixed << std::setprecision(3) << kmpMs
              << std::setw(10) << (int)kmpRes.positions.size() << "\n";

    std::cout << std::left  << std::setw(12) << "std::find"
              << std::right << std::setw(14) << "N/A"
              << std::setw(12) << std::fixed << std::setprecision(3) << stdMs
              << std::setw(10) << (int)stdRes.positions.size() << "\n";
}

int main() {
    std::cout << "========================================\n";
    std::cout << "  Project 12: Substring Pattern Matcher \n";
    std::cout << "  KMP vs std::string::find              \n";
    std::cout << "========================================\n";

    std::string sentence = "the quick brown fox jumps over the lazy dog. "
                           "the dog barked at the fox.";
    runBenchmark(sentence, "the", "Demo: sentence, pattern=\"the\"");

    for (int sz : {10000, 100000, 500000})
        runBenchmark(generateText(sz), "abcabc",
                     "Benchmark: N=" + std::to_string(sz));

    return 0;
}