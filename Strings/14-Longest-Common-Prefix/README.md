# 14. Longest Common Prefix

**Difficulty:** Easy

**Topics:** String, Trie

**Language:** C++

## Problem Statement

Write a function to find the longest common prefix string amongst an array of strings.

If there is no common prefix, return an empty string `""`.

## Examples

### Example 1:

* **Input:** `strs = ["flower", "flow", "flight"]`

* **Output:** `"fl"`

### Example 2:

* **Input:** `strs = ["dog", "racecar", "car"]`

* **Output:** `""`

* **Explanation:** There is no common prefix among the input strings.

## Constraints

* $1 \le \text{strs.length} \le 200$

* $0 \le \text{strs}[i].\text{length} \le 200$

* `strs[i]` consists of only lowercase English letters if it is non-empty.

## Intuition & Approach

### Vertical Scanning

Instead of comparing two full strings at a time (horizontal scanning), vertical scanning compares characters **column by column** across all strings simultaneously:

1. **Reference String:**

   * Guard against an empty vector input (`if (strs.empty()) return ""`).

   * Use the first string `strs[0]` as the reference (`first`). The longest common prefix cannot exceed the length of `strs[0]`.

2. **Column-by-Column Verification:**

   * Iterate through each character index $i$ from $0$ to `first.size() - 1`.

   * Let `c = first[i]`. For every remaining string `strs[j]` ($j \ge 1$), check two termination conditions:

     * **Length Exhaustion:** `i == strs[j].size()` — the current string is shorter than `first`, so no longer common prefix is possible.

     * **Character Mismatch:** `strs[j][i] != c` — the characters diverge at index $i$.

   * As soon as either condition triggers, immediately return `first.substr(0, i)`.

3. **Full Match Fallback:**

   * If the outer loop completes without encountering any mismatch or shorter string, the entire first string `first` is a common prefix of all strings in `strs`.

### Why Vertical Scanning Shines

When the input contains a very short string or diverges early (e.g., `strs[0]` is long, but `strs[1]` differs at index $0$), vertical scanning terminates in $\mathcal{O}(\text{minLen} \cdot N)$ worst-case and stops immediately at the first mismatch without scanning irrelevant suffixes.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(S)$

  Where $S$ is the sum of all characters across all strings in `strs`. In the worst case (when all $N$ strings are identical of length $M$), every character is compared once: $S = N \cdot M$.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space

  Uses only constant loop indices and references (excluding the space required for the returned prefix substring).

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
    string longestCommonPrefix(const vector<string>& strs) {
        if (strs.empty()) return "";

        const string& first = strs[0];
        for (size_t i = 0; i < first.size(); i++) {
            char c = first[i];
            for (size_t j = 1; j < strs.size(); j++) {
                if (i == strs[j].size() || strs[j][i] != c) {
                    return first.substr(0, i);
                }
            }
        }

        return first;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: "fl"
    cout << "Test 1: \"" << solver.longestCommonPrefix({"flower", "flow", "flight"}) << "\" | Expected: \"fl\"\n";

    // Test Case 2 -> Expected: ""
    cout << "Test 2: \"" << solver.longestCommonPrefix({"dog", "racecar", "car"}) << "\" | Expected: \"\"\n";

    // Test Case 3 -> Expected: ""
    cout << "Test 3: \"" << solver.longestCommonPrefix({"", "b"}) << "\" | Expected: \"\"\n";

    return 0;
}
```
