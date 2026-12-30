# 3964. Minimum Lights to Illuminate a Road

**Difficulty:** Medium

**Topics:** Array, Prefix Sum, Difference Array, Greedy

**Language:** C++

## Problem Statement

You are given an integer array `lights` of length $n$, representing positions $0$ through $n - 1$ on a road.

For each position $i$:

* If `lights[i] = v`, where $v > 0$, there is a working bulb at position $i$ that illuminates every position from $\max(0, i - v)$ to $\min(n - 1, i + v)$, inclusive.

* If `lights[i] = 0`, there is no working bulb at position $i$.

A position is **visible** if it is illuminated by at least one working bulb.

You may install additional bulbs at any positions. Each additional bulb installed at position $j$ illuminates positions from $\max(0, j - 1)$ to $\min(n - 1, j + 1)$, inclusive.

Return the **minimum number of additional bulbs** required to make every position on the road visible.

## Examples

### Example 1:

* **Input:** `lights = [0, 0, 0, 0]`

* **Output:** `2`

* **Explanation:**
  One optimal placement is:

  * Install an additional bulb at position `1`, illuminating positions `[0, 1, 2]`.

  * Install an additional bulb at position `3`, illuminating positions `[2, 3]`.

  Therefore, the minimum number of additional bulbs required is `2`.

### Example 2:

* **Input:** `lights = [0, 0, 0, 2, 0]`

* **Output:** `1`

* **Explanation:**

  * Since `lights[3] = 2`, the working bulb at position `3` illuminates positions `[1, 2, 3, 4]`.

  * Installing an additional bulb at position `1` illuminates positions `[0, 1, 2]`, making every position visible.

  * Therefore, the minimum number of additional bulbs required is `1`.

## Constraints

* $1 \le n == \text{lights.length} \le 10^5$

* $0 \le \text{lights}[i] \le n$

## Intuition & Approach

### Difference Array (Range Coverage) + Greedy Interval Covering

The problem separates cleanly into two linear-time phases:

1. **Determine Existing Coverage via Difference Array:**

   * Each existing working bulb at position $i$ with radius $v = \text{lights}[i] > 0$ illuminates the contiguous interval $[l, r]$ where:

     $$
     l = \max(0, i - v), \quad r = \min(n - 1, i + v)
     $$

   * Directly marking every element in $[l, r]$ would take $\mathcal{O}(n^2)$ time in the worst case.

   * Instead, use a difference array `diff` of size $n + 1$: perform `diff[l]++` and `diff[r + 1]--` in $\mathcal{O}(1)$ per bulb.

   * A single prefix-sum pass converts `diff` into a boolean visibility array `lit`, where `lit[i]` is `true` if the running coverage count is $> 0$.

2. **Greedy Placement of Additional Bulbs:**

   * Scan the road from left to right.

   * Whenever we encounter an unlit position $i$ (`!lit[i]`), we **must** cover $i$.

   * The rightmost position we can place a new bulb (of radius $1$) that still covers $i$ is $j = i + 1$. This bulb covers the entire range $[i, i + 2]$ (width $3$).

   * Because all positions strictly to the left of $i$ are already visible, placing the bulb at $i + 1$ strictly dominates placing it at $i - 1$ or $i$ by extending coverage as far right as possible.

   * Increment `added` and jump straight ahead by $3$ (`i += 3`). If position $i$ is already lit, simply advance `i++`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$

  Three linear passes over the road of length $N$ (building the difference array, computing prefix coverage, and greedily placing additional bulbs), each performing $\mathcal{O}(1)$ work per index.

* **Space Complexity:** $\mathcal{O}(N)$ auxiliary space

  Uses the difference array `diff` of size $N + 1$ and the boolean array `lit` of size $N$.

## C++ Implementation

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minAdditionalLights(const vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Convert difference array to prefix coverage
        int curr = 0;
        vector<bool> lit(n, false);
        for (int i = 0; i < n; i++) {
            curr += diff[i];
            if (curr > 0) {
                lit[i] = true;
            }
        }

        // Greedily cover each unlit position with a bulb of radius 1 (width 3)
        int added = 0;
        int i = 0;
        while (i < n) {
            if (!lit[i]) {
                added++;
                i += 3;
            } else {
                i++;
            }
        }

        return added;
    }
};

int main() {
    Solution solver;

    // Test Case 1: [0,0,0,0] -> Expected: 2
    cout << "Test 1: " << solver.minAdditionalLights({0, 0, 0, 0}) << " \n";

    // Test Case 2: [0,0,0,2,0] -> Expected: 1
    cout << "Test 2: " << solver.minAdditionalLights({0, 0, 0, 2, 0}) << " \n";

    // Test Case 3: [1,0,0,0,1] -> Expected: 1 (position 2 is dark)
    cout << "Test 3: " << solver.minAdditionalLights({1, 0, 0, 0, 1}) << "\n";

    return 0;
}
```
