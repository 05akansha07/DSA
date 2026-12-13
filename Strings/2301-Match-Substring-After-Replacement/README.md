# 2301. Match Substring After Replacement

**Difficulty:** Hard

**Topics:** Array, Hash Table, String, String Matching

**Language:** C++

## Problem Statement

You are given two strings `s` and `sub`. You are also given a 2D character array `mappings` where `mappings[i] = [old_i, new_i]` indicates that you may perform the following operation any number of times:

* Replace a character `old_i` of `sub` with `new_i`.

Each character in `sub` **cannot** be replaced more than once.

Return `true` if it is possible to make `sub` a substring of `s` by replacing zero or more characters according to `mappings`. Otherwise, return `false`.

A **substring** is a contiguous non-empty sequence of characters within a string.

## Examples

### Example 1:

* **Input:** `s = "fool3e7bar"`, `sub = "leet"`, `mappings = [["e","3"],["t","7"],["t","8"]]`

* **Output:** `true`

* **Explanation:** Replace the first `'e'` in `sub` with `'3'` and `'t'` in `sub` with `'7'`.
  Now `sub = "l3e7"` is a substring of `s`, so we return `true`.

### Example 2:

* **Input:** `s = "fooleetbar"`, `sub = "f00l"`, `mappings = [["o","0"]]`

* **Output:** `false`

* **Explanation:** The string `"f00l"` is not a substring of `s` and no replacements can be made. Note that replacements are directed (`'o'` $\to$ `'0'`, not `'0'` $\to$ `'o'`).

### Example 3:

* **Input:** `s = "Fool33tbaR"`, `sub = "leetd"`, `mappings = [["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]`

* **Output:** `true`

* **Explanation:** Replace the first and second `'e'` in `sub` with `'3'` and `'d'` in `sub` with `'b'`.
  Now `sub = "l33tb"` is a substring of `s`, so we return `true`.

## Constraints

* $1 \le \text{sub.length} \le s.\text{length} \le 5000$

* $0 \le \text{mappings.length} \le 1000$

* $\text{mappings}[i].\text{length} == 2$

* $\text{old}_i \ne \text{new}_i$

* `s` and `sub` consist of uppercase and lowercase English letters and digits.

* $\text{old}_i$ and $\text{new}_i$ are either uppercase or lowercase English letters or digits.

## Intuition & Approach

### Direct-Access Adjacency Matrix + Sliding Window Verification

1. **Single-Step Directed Replacements:**

   * The problem explicitly restricts each character index in `sub` to at most **one** replacement operation. This eliminates transitive chains (e.g., $A \to B \to C$ is not permitted on a single character), meaning valid transformations correspond strictly to direct edges $(\text{old}_i, \text{new}_i)$ present in `mappings`.

2. **ASCII Direct-Access Lookup Table:**

   * Since characters are restricted to standard ASCII alphanumeric characters (all within $[0, 127]$), we can represent the directed replacement rules using a fixed $128 \times 128$ boolean matrix `canReplace[128][128]`.

   * Compared to `unordered_map<char, unordered_set<char>>`, a static 2D boolean table fits entirely in L1 cache ($16\text{ KB}$) and provides deterministic $\mathcal{O}(1)$ lookup without hashing or pointer indirection.

3. **Window Alignment & Early Exit:**

   * Slide `sub` (of length $M$) across every possible starting alignment $i \in [0, N - M]$ in `s` (of length $N$).

   * For each offset $j \in [0, M - 1]$, verify whether `sub[j]` already equals `s[i + j]` or can be directly mapped via `canReplace[sub[j]][s[i + j]]`.

   * Break immediately upon the first mismatch at index $j$ and advance to the next starting position $i + 1$. If all $M$ characters match, return `true`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(K + (N - M + 1) \cdot M)$
  Where $N = s.\text{length}$, $M = \text{sub.length}$, and $K = \text{mappings.length}$. Building the lookup table takes $\mathcal{O}(K)$ time, and matching across all candidate windows takes $\mathcal{O}(N \cdot M)$ in the worst case ($5000 \times 5000 = 2.5 \times 10^7$ simple array lookups, running in a few milliseconds with early breaks).

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses a constant-size $128 \times 128$ boolean matrix regardless of input string lengths.

## C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <string>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    bool matchReplacement(const string& s, const string& sub, const vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};
        for (const auto& m : mappings) {
            canReplace[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool matched = true;
            for (int j = 0; j < m; j++) {
                unsigned char orig = sub[j];
                unsigned char target = s[i + j];
                if (orig != target && !canReplace[orig][target]) {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: true (1)
    cout << "Test 1: "
         << solver.matchReplacement("fool3e7bar", "leet", {{'e', '3'}, {'t', '7'}, {'t', '8'}})
         << endl;

    // Test Case 2 -> Expected: false (0)
    cout << "Test 2: "
         << solver.matchReplacement("fooleetbar", "f00l", {{'o', '0'}})
         << endl;

    // Test Case 3 -> Expected: true (1)
    cout << "Test 3: "
         << solver.matchReplacement("Fool33tbaR", "leetd", {{'e', '3'}, {'t', '7'}, {'t', '8'}, {'d', 'b'}, {'p', 'b'}})
         << endl;

    return 0;
}
```
