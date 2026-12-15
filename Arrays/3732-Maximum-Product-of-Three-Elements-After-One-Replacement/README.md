# 3732. Maximum Product of Three Elements After One Replacement

**Difficulty:** Medium

**Topics:** Array, Math, Greedy

**Language:** C++

## Problem Statement

You are given an integer array `nums`.

You must replace **exactly one** element in the array with any integer value in the range $[-10^5, 10^5]$ (inclusive).

After performing this single replacement, determine the **maximum possible product** of any three elements at distinct indices from the modified array.

Return an integer denoting the maximum product achievable.

## Examples

### Example 1:

* **Input:** `nums = [-5, 7, 0]`

* **Output:** `3500000`

* **Explanation:**
  Replacing `0` with $-10^5$ gives the array `[-5, 7, -105]`, which has a product $(-5) \times 7 \times (-10^5) = 3500000$. The maximum product is `3500000`.

### Example 2:

* **Input:** `nums = [-4, -2, -1, -3]`

* **Output:** `1200000`

* **Explanation:**
  Two ways to achieve the maximum product include:

  * `[-4, -2, -3]` $\to$ replace `-2` with $10^5$ $\to$ product $= (-4) \times 10^5 \times (-3) = 1200000$.

  * `[-4, -1, -3]` $\to$ replace `-1` with $10^5$ $\to$ product $= (-4) \times 10^5 \times (-3) = 1200000$.

  The maximum product is `1200000`.

### Example 3:

* **Input:** `nums = [0, 10, 0]`

* **Output:** `0`

* **Explanation:**
  There is no way to replace an element with another integer and not have a `0` in the array. Hence, the product of all three elements will always be `0`, and the maximum product is `0`.

## Constraints

* $3 \le \text{nums.length} \le 10^5$

* $-10^5 \le \text{nums}[i] \le 10^5$

## Intuition & Approach

### Greedy Magnitude Selection & Sign Alignment

1. **Freedom of Sign via Replacement:**

   * Because we can replace **any single element** (at some third index $k \notin \{i, j\}$) with either $+10^5$ or $-10^5$, we have complete control over both the maximum possible magnitude ($10^5$) and the overall sign of the three-element product!

   * Specifically, for any two retained elements $x$ and $y$ at distinct indices $i$ and $j$:

     * If $x \cdot y > 0$ (both positive or both negative), we replace a third element with $+10^5$ to yield $+10^5 \cdot \vert x \vert \cdot \vert y \vert$.

     * If $x \cdot y < 0$ (one positive and one negative), we replace a third element with $-10^5$ to yield $+10^5 \cdot \vert x \vert \cdot \vert y \vert$.

     * If $x \cdot y = 0$ (at least one of the top two magnitudes is $0$, meaning at least $n - 1$ elements in `nums` are $0$), any triplet must include at least one remaining $0$, yielding $0$.

2. **Maximizing Magnitude:**

   * Since $n \ge 3$, after choosing the two elements with the largest absolute values ($\text{max}$ and $\text{secMax}$), there is always at least one other index available in `nums` to overwrite with $\pm 10^5$.

   * Therefore, the problem reduces entirely to finding the two largest absolute values in `nums` and multiplying them by $10^5$:

     $$
     \text{Maximum Product} = \text{max} \times \text{secMax} \times 100000
     $$

3. **Overflow Prevention:**

   * With $\vert \text{nums}[i] \vert \le 10^5$, the product can reach $10^5 \times 10^5 \times 10^5 = 10^{15}$, which exceeds 32-bit signed integer limits ($2.14 \times 10^9$) but fits cleanly within a 64-bit signed integer (`long long`, up to $\approx 9.22 \times 10^{18}$).

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Performs a single linear scan through `nums` to track the top two absolute magnitudes.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses only scalar 64-bit integer variables without sorting or extra allocations.

## C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    long long maxProduct(const vector<int>& nums) {
        long long maxVal = 0;
        long long secMax = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            long long val = llabs(1LL * nums[i]);
            if (val > maxVal) {
                secMax = maxVal;
                maxVal = val;
            } else if (val > secMax) {
                secMax = val;
            }
        }

        return maxVal * secMax * 100000LL;
    }
};

int main() {
    Solution solver;

    // Test Case 1: nums = [-5,7,0] -> Expected: 3500000
    cout << "Test 1: " << solver.maxProduct({-5, 7, 0}) << endl;

    // Test Case 2: nums = [-4,-2,-1,-3] -> Expected: 1200000
    cout << "Test 2: " << solver.maxProduct({-4, -2, -1, -3}) << endl;

    // Test Case 3: nums = [0,10,0] -> Expected: 0
    cout << "Test 3: " << solver.maxProduct({0, 10, 0}) << endl;

    return 0;
}
```
