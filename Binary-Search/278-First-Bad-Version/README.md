# 278. First Bad Version

**Difficulty:** Easy

**Topics:** Binary Search, Interactive

**Language:** C++

## Problem Statement

You are a product manager and currently leading a team to develop a new product. Unfortunately, the latest version of your product fails the quality check. Since each version is developed based on the previous version, all the versions after a bad version are also bad.

Suppose you have $n$ versions $[1, 2, \dots, n]$ and you want to find out the **first bad one**, which causes all the following ones to be bad.

You are given an API `bool isBadVersion(version)` which returns whether `version` is bad. Implement a function to find the first bad version. You should minimize the number of calls to the API.

## Examples

### Example 1:

* **Input:** `n = 5`, `bad = 4`

* **Output:** `4`

* **Explanation:**

  * `call isBadVersion(3)` $\to$ `false`

  * `call isBadVersion(5)` $\to$ `true`

  * `call isBadVersion(4)` $\to$ `true`

  Then `4` is the first bad version.

### Example 2:

* **Input:** `n = 1`, `bad = 1`

* **Output:** `1`

## Constraints

* $1 \le \text{bad} \le n \le 2^{31} - 1$

## Intuition & Approach

### Binary Search (Lower-Bound Variant)

1. **Monotonic Search Space:**

   * The version states form a monotonic sequence of booleans:
     

     $$
     [\underbrace{\text{false}, \text{false}, \dots, \text{false}}_{\text{good versions}}, \underbrace{\text{true}, \text{true}, \dots, \text{true}}_{\text{bad versions}}]
     $$

   * Finding the **first** bad version is equivalent to finding the leftmost index where `isBadVersion(version)` returns `true`.

2. **Overflow-Safe Midpoint Calculation:**

   * Because $n$ can be up to $2^{31} - 1$, computing `(left + right) / 2` can overflow a 32-bit signed integer.

   * Instead, compute:
     

     $$
     \text{mid} = \text{left} + \frac{\text{right} - \text{left}}{2}
     $$

3. **Search Interval Narrowing:**

   * Initialize `left = 1` and `right = n`, looping while `left < right`.

   * If `isBadVersion(mid)` is `true`, the first bad version is at `mid` or strictly to its left $\to$ set `right = mid`.

   * If `isBadVersion(mid)` is `false`, `mid` and everything before it are good $\to$ set `left = mid + 1`.

   * When the loop terminates, `left == right` converges directly on the first bad version.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(\log N)$
  Each API call halves the remaining search space, making at most $\lceil \log_2 N \rceil$ calls.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses only three scalar integer variables (`left`, `right`, `mid`).

## C++ Implementation

```cpp
#include <iostream>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

// Mock API for local testing
int g_badVersion = 1;
bool isBadVersion(int version) {
    return version >= g_badVersion;
}

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;
            if (isBadVersion(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 5, bad = 4 -> Expected: 4
    g_badVersion = 4;
    cout << "Test 1: " << solver.firstBadVersion(5) << " \n";

    // Test Case 2: n = 1, bad = 1 -> Expected: 1
    g_badVersion = 1;
    cout << "Test 2: " << solver.firstBadVersion(1) << " \n";

    return 0;
}
```
