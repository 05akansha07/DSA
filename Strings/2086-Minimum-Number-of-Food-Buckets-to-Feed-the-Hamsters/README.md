# 2086. Minimum Number of Food Buckets to Feed the Hamsters

**Difficulty:** Medium

**Topics:** String, Dynamic Programming, Greedy

**Language:** C++

## Problem Statement

You are given a 0-indexed string `hamsters` where `hamsters[i]` is either:

* `'H'` indicating that there is a hamster at index $i$, or

* `'.'` indicating that index $i$ is empty.

You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is at least one food bucket to its left or to its right. More formally, a hamster at index $i$ can be fed if you place a food bucket at index $i - 1$ and/or at index $i + 1$.

Return the **minimum number of food buckets** you should place at empty indices to feed all the hamsters or `-1` if it is impossible to feed all of them.

## Examples

### Example 1:

* **Input:** `hamsters = "H..H"`

* **Output:** `2`

* **Explanation:** We place two food buckets at indices $1$ and $2$.
  It can be shown that if we place only one food bucket, one of the hamsters will not be fed.

### Example 2:

* **Input:** `hamsters = ".H.H."`

* **Output:** `1`

* **Explanation:** We place one food bucket at index $2$, which feeds both the hamster at index $1$ and the hamster at index $3$.

### Example 3:

* **Input:** `hamsters = ".HHH."`

* **Output:** `-1`

* **Explanation:** Even if we place a food bucket at every empty index ($0$ and $4$), the middle hamster at index $2$ has no adjacent empty space and cannot eat.

## Constraints

* $1 \le \text{hamsters.length} \le 10^5$

* `hamsters[i]` is either `'H'` or `'.'`.

## Intuition & Approach

### Left-to-Right Greedy Placement

When scanning from left to right and encountering an unfed hamster `'H'` at index $i$, there are at most two candidate positions to place a bucket: index $i + 1$ (to its right) or index $i - 1$ (to its left).

1. **Prioritizing Right Placement (`i + 1`):**

   * All hamsters strictly to the left of index $i$ have already been fed.

   * Placing a bucket at index $i - 1$ only feeds the current hamster at $i$, offering zero benefit to upcoming hamsters.

   * Conversely, placing a bucket at index $i + 1$ (whenever $i + 1 < n$ and `hamsters[i + 1] == '.'`) feeds the hamster at $i$ **and** simultaneously covers a potential hamster at index $i + 2$.

   * When we place a bucket at $i + 1$, index $i + 2$ is automatically satisfied if it contains `'H'` (or is empty). We increment `count` and advance `i += 2` (which, together with the loop's `i++`, skips directly to index $i + 3$).

2. **Fallback to Left Placement (`i - 1`):**

   * If placing a bucket on the right is impossible (either $i = n - 1$ or `hamsters[i + 1] == 'H'`), we must place a bucket at index $i - 1$ (provided $i - 1 \ge 0$ and `hamsters[i - 1] == '.'`).

   * *(Note: Always verify bounds `i - 1 >= 0` **before** accessing `hamsters[i - 1]` to prevent out-of-bounds memory access).*

3. **Impossibility Condition:**

   * If neither `i + 1` nor `i - 1` is an available empty slot `'.'`, the hamster at index $i$ is trapped (e.g., `"H"`, `"HH..."`, `"...HH"`, or `"...HHH..."`). Return `-1` immediately.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  Performs a single linear scan across the string of length $N$, with each index visited at most once.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space

  Operates in-place without modifying the string or allocating auxiliary data structures.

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
    int minimumBuckets(const string& hamsters) {
        int n = hamsters.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {
                // Greedily place bucket to the right to potentially feed hamster at i + 2
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    i += 2;
                    count++;
                } 
                // Otherwise, fallback to placing bucket on the left
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    count++;
                } 
                // Neither side has an empty slot
                else {
                    return -1;
                }
            }
        }

        return count;
    }
};

int main() {
    Solution solver;

    // Test Case 1: hamsters = "H..H" -> Expected: 2
    cout << "Test 1: " << solver.minimumBuckets("H..H") << " | Expected: 2\n";

    // Test Case 2: hamsters = ".H.H." -> Expected: 1
    cout << "Test 2: " << solver.minimumBuckets(".H.H.") << " | Expected: 1\n";

    // Test Case 3: hamsters = ".HHH." -> Expected: -1
    cout << "Test 3: " << solver.minimumBuckets(".HHH.") << " | Expected: -1\n";

    return 0;
}
```
