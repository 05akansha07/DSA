# 2053. Kth Distinct String in an Array

**Difficulty:** Easy

**Topics:** Array, Hash Table, String, Counting

**Language:** C++

## Problem Statement

A **distinct string** is a string that is present only **once** in an array.

Given an array of strings `arr`, and an integer `k`, return the $k^{\text{th}}$ **distinct string** present in `arr`. If there are **fewer** than `k` distinct strings, return an empty string `""`.

**Note:** The strings are considered in the **order in which they appear** in the array.

## Examples

### Example 1:

* **Input:** `arr = ["d", "b", "c", "b", "c", "a"]`, `k = 2`

* **Output:** `"a"`

* **Explanation:**
  The only distinct strings in `arr` are `"d"` and `"a"`.
  `"d"` appears 1st, so it is the 1st distinct string.
  `"a"` appears 2nd, so it is the 2nd distinct string.
  Since `k == 2`, `"a"` is returned.

### Example 2:

* **Input:** `arr = ["aaa", "aa", "a"]`, `k = 1`

* **Output:** `"aaa"`

* **Explanation:**
  All strings in `arr` are distinct, so the 1st string `"aaa"` is returned.

### Example 3:

* **Input:** `arr = ["a", "b", "a"]`, `k = 3`

* **Output:** `""`

* **Explanation:**
  The only distinct string is `"b"`. Since there are fewer than `3` distinct strings, we return an empty string `""`.

## Constraints

* $1 \le k \le \text{arr.length} \le 1000$

* $1 \le \text{arr}[i].\text{length} \le 5$

* `arr[i]` consists of lowercase English letters.

## Intuition & Approach

### Two-Pass Frequency Counting with Hash Map

Because the problem requires returning the $k^{\text{th}}$ distinct string **in its original array order**, we need both accurate frequency counts and order preservation.

1. **Pass 1 — Frequency Counting:**

   * Use an `unordered_map<string, int> freq` to record how many times each string appears in `arr`.

   * Pre-allocate bucket capacity using `freq.reserve(arr.size())` to minimize rehashing overhead.

2. **Pass 2 — Order-Preserving Selection:**

   * Iterate through `arr` a second time in its original order.

   * Whenever a string `s` satisfies `freq[s] == 1`, decrement `k`.

   * As soon as `k == 0`, return `s` immediately as the $k^{\text{th}}$ distinct string.

3. **Insufficient Distinct Strings Fallback:**

   * If the second loop finishes without `k` reaching `0`, there are fewer than $k$ distinct strings in `arr`, so return `""`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N \cdot L)$ average

  Where $N = \text{arr.length}$ and $L$ is the average length of the strings in `arr` ($L \le 5$). Both passes iterate through $N$ strings with $\mathcal{O}(L)$ expected hashing and comparison time per string.

* **Space Complexity:** $\mathcal{O}(N \cdot L)$ auxiliary space

  In the worst case (when all strings are distinct), the hash map stores all $N$ strings of length up to $L$.

## C++ Implementation

```cpp
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    string kthDistinct(const vector<string>& arr, int k) {
        unordered_map<string, int> freq;
        freq.reserve(arr.size());

        for (const string& s : arr) {
            freq[s]++;
        }

        for (const string& s : arr) {
            if (freq[s] == 1) {
                k--;
                if (k == 0) {
                    return s;
                }
            }
        }

        return "";
    }
};

int main() {
    Solution solver;

    // Test Case 1: ["d","b","c","b","c","a"], k = 2 -> Expected: "a"
    cout << "Test 1: \"" << solver.kthDistinct({"d", "b", "c", "b", "c", "a"}, 2)
         << "\" | Expected: \"a\"\n";

    // Test Case 2: ["aaa","aa","a"], k = 1 -> Expected: "aaa"
    cout << "Test 2: \"" << solver.kthDistinct({"aaa", "aa", "a"}, 1)
         << "\" | Expected: \"aaa\"\n";

    // Test Case 3: ["a","b","a"], k = 3 -> Expected: ""
    cout << "Test 3: \"" << solver.kthDistinct({"a", "b", "a"}, 3)
         << "\" | Expected: \"\"\n";

    return 0;
}
```
