# 1961. Check If String Is a Prefix of Array

**Difficulty:** Easy

**Topics:** Array, Two Pointers, String

**Language:** C++

## Problem Statement

Given a string `s` and an array of strings `words`, determine whether `s` is a **prefix string** of `words`.

A string `s` is a **prefix string** of `words` if `s` can be made by concatenating the first $k$ strings in `words` for some positive $k$ no larger than `words.length`.

Return `true` if `s` is a prefix string of `words`, or `false` otherwise.

## Examples

### Example 1:

* **Input:** `s = "iloveleetcode"`, `words = ["i", "love", "leetcode", "apples"]`

* **Output:** `true`

* **Explanation:** `s` can be made by concatenating `"i"`, `"love"`, and `"leetcode"` together.

### Example 2:

* **Input:** `s = "iloveleetcode"`, `words = ["apples", "i", "love", "leetcode"]`

* **Output:** `false`

* **Explanation:** It is impossible to make `s` using a prefix of `words`.

## Constraints

* $1 \le \text{words.length} \le 100$

* $1 \le \text{words}[i].\text{length} \le 20$

* $1 \le s.\text{length} \le 1000$

* `words[i]` and `s` consist of only lowercase English letters.

## Intuition & Approach

### In-Place Pointer Matching (Zero Allocation)

Instead of explicitly concatenating strings from `words` into a temporary buffer and comparing against `s`, we can stream characters directly using a pointer index `idx` into `s`:

1. **Streaming Comparison:**
   * Initialize `size_t idx = 0` to track the current position in `s`.
   * Iterate through each word `w` in `words` in order.
   * For each character `c` in `w`, check two failure conditions:
     * **Mid-Word Cutoff (`idx == s.size()`):** We exhausted `s` before finishing the current word `w`. Since `s` must be formed by **complete** words from `words`, return `false` immediately.
     * **Character Mismatch (`s[idx] != c`):** The current character does not match the expected character in `s`, so return `false`.
   * Advance `idx++` on each matching character.

2. **Exact Word-Boundary Termination:**
   * Immediately **after** finishing the inner loop for word `w`, check if `idx == s.size()`.
   * If true, `s` matched the exact concatenation of the first $k$ complete words in `words`—return `true`.

3. **Insufficient Words Fallback:**
   * If all words in `words` are consumed and `idx < s.size()`, then `s` is longer than the concatenation of the entire array—return `false`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(S)$

  Where $S$ is the length of `s`. In the worst case, we compare up to $S$ characters (plus at most one failing comparison) before terminating.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space

  Uses only a single index variable `idx` without allocating any concatenated string buffer.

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
    bool isPrefixString(const string& s, const vector<string>& words) {
        size_t idx = 0;
        for (const string& w : words) {
            for (char c : w) {
                if (idx == s.size() || s[idx] != c) {
                    return false;
                }
                idx++;
            }
            if (idx == s.size()) {
                return true;
            }
        }
        return false;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: true (1)
    cout << "Test 1: "
         << solver.isPrefixString("iloveleetcode", {"i", "love", "leetcode", "apples"})
         << " \n";

    // Test Case 2 -> Expected: false (0)
    cout << "Test 2: "
         << solver.isPrefixString("iloveleetcode", {"apples", "i", "love", "leetcode"})
         << " \n";

    // Test Case 3 (mid-word cutoff) -> Expected: false (0)
    cout << "Test 3: "
         << solver.isPrefixString("ilove", {"i", "loveleetcode"})
         << " \n";

    return 0;
}
```
