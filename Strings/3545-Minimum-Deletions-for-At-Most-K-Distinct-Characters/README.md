# 3545. Minimum Deletions for At Most K Distinct Characters

**Difficulty:** Easy

**Topics:** Hash Table, String, Greedy, Sorting, Counting

**Language:** C++

## Problem Statement

You are given a string `s` consisting of lowercase English letters, and an integer `k`.

Your task is to delete some (possibly none) of the characters in the string so that the number of distinct characters in the resulting string is **at most** `k`.

Return the **minimum number of deletions** required to achieve this.

## Examples

### Example 1:

* **Input:** `s = "abc"`, `k = 2`

* **Output:** `1`

* **Explanation:**
  * `s` has three distinct characters: `'a'`, `'b'`, and `'c'`, each with a frequency of $1$.
  * Since we can have at most $k = 2$ distinct characters, remove all occurrences of any one character from the string.
  * For example, removing all occurrences of `'c'` results in at most `k` distinct characters. Thus, the answer is `1`.

### Example 2:

* **Input:** `s = "aabb"`, `k = 2`

* **Output:** `0`

* **Explanation:**
  * `s` has two distinct characters (`'a'` and `'b'`) with frequencies of $2$ and $2$, respectively.
  * Since we can have at most $k = 2$ distinct characters, no deletions are required. Thus, the answer is `0`.

### Example 3:

* **Input:** `s = "yyyzz"`, `k = 1`

* **Output:** `2`

* **Explanation:**
  * `s` has two distinct characters (`'y'` and `'z'`) with frequencies of $3$ and $2$, respectively.
  * Since we can have at most $k = 1$ distinct character, remove all occurrences of `'z'`.
  * Thus, the minimum number of deletions is `2`.

## Constraints

* $1 \le s.\text{length} \le 16$

* $1 \le k \le 16$

* `s` consists only of lowercase English letters.

## Intuition & Approach

### Greedy Frequency Elimination

To keep at most $k$ distinct characters while minimizing total deletions, we should **keep the $k$ most frequent characters** and completely delete all remaining distinct characters (which naturally have the lowest frequencies).

1. **Frequency Counting:**
   * Since `s` contains only lowercase English letters, maintain a fixed-size frequency array `vector<int> freq(26, 0)`.
   * Count the occurrences of each character via `freq[ch - 'a']++`.

2. **Sorting Frequencies:**
   * Sort `freq` in ascending order (`sort(begin(freq), end(freq))`).
   * The largest $k$ frequencies now reside at the end of the array: indices $[26 - k, 25]$.
   * The remaining $26 - k$ smallest frequencies (which include all absent characters with frequency $0$, as well as the least frequent present characters that must be eliminated) reside in indices $[0, 26 - k - 1]$.

3. **Summing Deletions:**
   * Sum the first $26 - k$ elements using `std::accumulate(begin(freq), end(freq) - k, 0)`.
   * Absent characters contribute $0$ to the sum, and if the number of distinct characters is already $\le k$, all elements in $[0, 26 - k - 1]$ are $0$, yielding `0` deletions automatically.

*(Note: Remember to include `#include <numeric>` when using `std::accumulate` in strict C++ compilation environments.)*

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N + \Sigma \log \Sigma)$
  Where $N$ is the length of the string `s` and $\Sigma = 26$ is the fixed alphabet size. Since $\Sigma$ is constant, sorting $26$ integers takes $\mathcal{O}(1)$ time, making the overall runtime $\mathcal{O}(N)$.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses a fixed-size vector of $26$ integers regardless of input size.

## C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minDeletion(const string& s, int k) {
        vector<int> freq(26, 0);
        for (char ch : s) {
            freq[ch - 'a']++;
        }
        sort(begin(freq), end(freq));
        return accumulate(begin(freq), end(freq) - k, 0);
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abc", k = 2 -> Expected: 1
    cout << "Test 1: " << solver.minDeletion("abc", 2) << "\n";

    // Test Case 2: s = "aabb", k = 2 -> Expected: 0
    cout << "Test 2: " << solver.minDeletion("aabb", 2) << "\n";

    // Test Case 3: s = "yyyzz", k = 1 -> Expected: 2
    cout << "Test 3: " << solver.minDeletion("yyyzz", 1) << "\n";

    return 0;
}
```
