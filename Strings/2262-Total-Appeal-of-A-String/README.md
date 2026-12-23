# 2262. Total Appeal of A String

**Difficulty:** Hard

**Topics:** Hash Table, String, Dynamic Programming, Combinatorics

**Language:** C++

## Problem Statement

The **appeal** of a string is the number of **distinct** characters found in the string.

* For example, the appeal of `"abbca"` is `3` because it has `3` distinct characters: `'a'`, `'b'`, and `'c'`.

Given a string `s`, return the **total appeal of all of its substrings**.

A **substring** is a contiguous sequence of characters within a string.

## Examples

### Example 1:

* **Input:** `s = "abbca"`

* **Output:** `28`

* **Explanation:** The following are the substrings of `"abbca"`:

  * Length 1: `"a"`, `"b"`, `"b"`, `"c"`, `"a"` $\to$ appeal: $1, 1, 1, 1, 1$ (sum = $5$).

  * Length 2: `"ab"`, `"bb"`, `"bc"`, `"ca"` $\to$ appeal: $2, 1, 2, 2$ (sum = $7$).

  * Length 3: `"abb"`, `"bbc"`, `"bca"` $\to$ appeal: $2, 2, 3$ (sum = $7$).

  * Length 4: `"abbc"`, `"bbca"` $\to$ appeal: $3, 3$ (sum = $6$).

  * Length 5: `"abbca"` $\to$ appeal: $3$ (sum = $3$).

  * Total sum: $5 + 7 + 7 + 6 + 3 = 28$.

### Example 2:

* **Input:** `s = "code"`

* **Output:** `20`

* **Explanation:** The following are the substrings of `"code"`:

  * Length 1: `"c"`, `"o"`, `"d"`, `"e"` $\to$ appeal: $1, 1, 1, 1$ (sum = $4$).

  * Length 2: `"co"`, `"od"`, `"de"` $\to$ appeal: $2, 2, 2$ (sum = $6$).

  * Length 3: `"cod"`, `"ode"` $\to$ appeal: $3, 3$ (sum = $6$).

  * Length 4: `"code"` $\to$ appeal: $4$ (sum = $4$).

  * Total sum: $4 + 6 + 6 + 4 = 20$.

## Constraints

* $1 \le s.\text{length} \le 10^5$

* `s` consists of lowercase English letters.

## Intuition & Approach

### Contribution Technique (Counting Substrings per Character Occurrence)

Instead of evaluating each of the $\frac{n(n + 1)}{2}$ substrings individually, we invert the counting perspective: **for each index $i$, how many substrings count `s[i]` as a distinct character?**

1. **Avoiding Double-Counting:**

   * A character `ch = s[i]` contributes $+1$ to the appeal of a substring `s[l..r]` ($l \le i \le r$) **if and only if** index $i$ is the **first (leftmost)** occurrence of `ch` inside `s[l..r]`.

   * Let `last[ch]` store the most recent index where character `ch` appeared before index $i$ (initialized to `-1` if it has not yet appeared).

2. **Counting Valid Boundaries $(l, r)$:**

   * **Left Boundary ($l$):** Must lie strictly after `last[ch]` and at or before $i$, i.e., $l \in [\text{last}[\text{ch}] + 1, i]$. The number of valid choices for $l$ is:
     $$\text{lastStart} = i - \text{last}[\text{ch}]$$

   * **Right Boundary ($r$):** Can be any index from $i$ to the end of the string, i.e., $r \in [i, n - 1]$. The number of valid choices for $r$ is:
     $$\text{rightEnd} = n - i$$

   * By the multiplication principle, the total number of substrings for which `s[i]` is the first occurrence of its character is:
     $$\text{Contribution}(i) = \text{lastStart} \times \text{rightEnd}$$

3. **State Update & Overflow Prevention:**

   * Accumulate `1LL * lastStart * rightEnd` into a 64-bit integer `result` (since for $n = 10^5$, the total appeal can reach $\sim 10^{10}$, overflowing a 32-bit `int`).

   * Update `last[ch] = i` after computing the contribution.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Where $N$ is the length of the string `s`. Performs a single linear pass with $\mathcal{O}(1)$ array lookups and arithmetic per character.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses a fixed-size vector of $26$ integers (`last`) regardless of input length.

## C++ Implementation

```cpp
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    long long appealSum(const string& s) {
        vector<int> last(26, -1);
        int n = s.size();
        long long result = 0;

        for (int i = 0; i < n; i++) {
            int ch = s[i] - 'a';
            int lastStart = i - last[ch];
            int rightEnd = n - i;

            result += 1LL * lastStart * rightEnd;
            last[ch] = i;
        }

        return result;
    }
};

int main() {
    Solution solver;

    // Test Case 1: "abbca" -> Expected: 28
    cout << "Test 1: " << solver.appealSum("abbca") << " \n";

    // Test Case 2: "code" -> Expected: 20
    cout << "Test 2: " << solver.appealSum("code") << " \n";

    return 0;
}
```
