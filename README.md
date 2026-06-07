# Substring-pattern-matcher
# Project 12 — Substring Pattern Matcher (KMP)

## Algorithm
KMP (Knuth-Morris-Pratt) compared against std::string::find.
Reports number of character comparisons and runtime for both.

## File Structure
```
include/kmp.h        — Header: KMP and StdSearch declarations
src/kmp.cpp          — KMP algorithm + std::string::find wrapper
src/main.cpp         — Demo and benchmark application
src/test_kmp.cpp     — 9 unit tests (assert-based)
report.md            — Complexity analysis and timing report
```

## Requirements
- g++ with C++17 support (MinGW-w64 on Windows)

## Build and Run

### Demo / Benchmark
```
g++ -std=c++17 -Iinclude src/kmp.cpp src/main.cpp -o demo
./demo
```

### Unit Tests
```
g++ -std=c++17 -Iinclude src/kmp.cpp src/test_kmp.cpp -o tests
./tests
```
