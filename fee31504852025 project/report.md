# Project 12 — Substring Pattern Matcher
### Algorithm: KMP (Knuth-Morris-Pratt) vs std::string::find

---

## 1. Data Structures Used

| Component        | Structure                  | Purpose                                                                       |
|------------------|----------------------------|----------------------------------------------------------------               |
| Failure function | `std::vector<int>` (size m)| Stores longest proper prefix-suffix lengths for each position in pattern      |
| Match positions  | `std::vector<int>`         | Stores all 0-based start indices of matches found                             |
| Result bundle    | `struct SearchResult`      | Pairs match positions with comparison count                                   |

---

## 2. Algorithm Description: KMP

KMP avoids redundant comparisons by precomputing a **failure function**
on the pattern before searching.

**Step 1 — Build failure function** `fail[0..m-1]`:
`fail[i]` = length of the longest proper prefix of `pattern[0..i]`
that is also a suffix.

Example for pattern `"abab"`:

| i | pattern[i] | fail[i] |
|---|------------|---------|
| 0 | a          | 0       |
| 1 | b          | 0       |
| 2 | a          | 1       |
| 3 | b          | 2       |

**Step 2 — Search**: Slide pointer `q` (characters matched so far) along
the text. On a mismatch, instead of restarting from scratch, jump with
`q = fail[q-1]`, skipping already-matched prefixes.

---

## 3. Complexity Analysis

### KMP

| Phase                  | Time   | Space   |
|------------------------|--------|---------|
| Build failure function | Θ(m)   | Θ(m)    |
| Search                 | Θ(n)   | Θ(1)    |
| **Total**              | **Θ(n + m)** | **Θ(m)** |

*n = text length, m = pattern length*

The index `i` advances at most n times and never goes back. The match
pointer `q` can only fall back as many times as it has advanced, so
total work is bounded by 2n — giving a strict Θ(n) search phase.

Worst case: Ω(n + m) — even on adversarial inputs such as
text = "aaa...a" and pattern = "aaab", KMP performs at most n + m
comparisons.

### std::string::find

Uses an implementation-defined algorithm (commonly Boyer-Moore-Horspool).
Its internal comparison count is not exposed to the caller and is
reported as N/A. It benefits from CPU-level optimisations (SIMD,
cache-friendly memory access).

---

## 4. Empirical Timing Measurements

**Setup:** Windows, g++ -O2 -std=c++17.
Pattern = `"abcabc"` (6 chars), text = synthetic stressed string
(mix of `'a'`, `'b'`, `'c'`).

| N (text length) | KMP Comparisons | KMP Time (ms) | std::find Time (ms) | Matches |
|-----------------|-----------------|---------------|---------------------|---------|
| 10,000          | 15,713          | 0.689         | 0.085               | 0       |
| 100,000         | 157,141         | 6.769         | 0.911               | 0       |
| 500,000         | 785,713         | 27.330        | 4.323               | 0       |

**Demo — realistic sentence** (n=71, pattern=`"the"`):

| Algorithm | Comparisons | Time (ms) | Matches |
|-----------|-------------|-----------|---------|
| KMP       | 72          | 0.015     | 4       |
| std::find | N/A         | 0.003     | 4       |

---

## 5. Discussion

- **KMP comparisons scale linearly** with N (15,713 → 157,141 → 785,713
  is exactly 10× and 50× as N grows), confirming the Θ(n) search bound.
- **std::string::find is faster in practice** despite no better worst-case
  guarantee, due to low-level CPU optimisations not available in a
  portable C++ implementation.
- Both algorithms find **identical match positions** on all tested inputs,
  verified by 9 unit tests.
- KMP's theoretical advantage is most visible on adversarial inputs where
  naive approaches degrade to O(nm) — KMP always stays at Θ(n + m).

End