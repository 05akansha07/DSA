# 3884. First Matching Character From Both Ends

**Difficulty:** Easy

**Topics:** Two Pointers, String

**Language:** C++

## Problem Statement

You are given a string `s` of length $n$ consisting of lowercase English letters.

Return the **smallest index** $i$ such that $s[i] == s[n - i - 1]$.

If no such index exists, return `-1`.

## Examples

### Example 1:

* **Input:** `s = "abcacbd"`
* **Output:** `1`
* **Explanation:**
  At index $i = 1$, $s[1]$ and $s[5]$ are both `'b'`.
  No smaller index satisfies the condition, so the answer is `1`.

### Example 2:

* **Input:** `s = "abc"`
* **Output:** `1`
* **Explanation:**
  At index $i = 1$, the two compared positions coincide ($n - 1 - 1 = 1$), so both characters are `'b'`.
  No smaller index satisfies the condition, so the answer is `1`.

### Example 3:

* **Input:** `s = "abcdab"`
* **Output:** `-1`
* **Explanation:**
  For every index $i$, the characters at positions $i$ and $n - i - 1$ are different.
  Therefore, no valid index exists, so the answer is `-1`.

## Constraints

* $1 \le n == s.\text{length} \le 100$
* `s` consists of lowercase English letters.

## Intuition & Approach

### Symmetric Two-Pointer Scan (Half-Traversal)

1. **Symmetry of Comparison:**
   * Comparing index $i$ with $n - i - 1$ checks mirror pairs equidistant from the start and end of the string.
   * For any $i > \lfloor n / 2 \rfloor$, the pair $(i, n - i - 1)$ has already been checked in reverse order at index $j = n - i - 1 \le \lfloor n / 2 \rfloor$.
   * Therefore, scanning $i$ strictly from $0$ up to $\lfloor n / 2 \rfloor$ covers every unique symmetric pair in ascending order of $i$.

2. **Odd vs. Even Length Behavior:**
   * **Odd Length ($n = 2k + 1$):** At $i = \lfloor n / 2 \rfloor = k$, the mirror index is $(2k + 1) - k - 1 = k$. Thus $s[k] == s[k]$ trivially evaluates to `true`, guaranteeing a match at or before the midpoint for all odd-length strings (as seen in Example 2).
   * **Even Length ($n = 2k$):** At $i = k$, $n - k - 1 = k - 1$, which already corresponds to the pair checked at $i = k - 1$. If no match is found in $[0, k - 1]$, no matching index exists.

3. **Early Termination:**
   * Because we iterate $i$ upward starting from $0$, the very first index where $s[i] == s[n - i - 1]$ is guaranteed to be the smallest valid index and can be returned immediately.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Iterates through at most $\lfloor N / 2 \rfloor + 1$ characters, performing $\mathcal{O}(1)$ work per step.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses only constant scalar integer variables without extra memory allocations.

## C++ Implementation

```cpp
#include <iostream>
#include <string>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int firstMatchingIndex(const string& s) {
        int n = s.size();
        for (int i = 0; i <= n / 2; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abcacbd" -> Expected: 1
    cout << "Test 1: " << solver.firstMatchingIndex("abcacbd") << endl;

    // Test Case 2: s = "abc" -> Expected: 1
    cout << "Test 2: " << solver.firstMatchingIndex("abc") << endl;

    // Test Case 3: s = "abcdab" -> Expected: -1
    cout << "Test 3: " << solver.firstMatchingIndex("abcdab") << endl;

    return 0;
}
```
