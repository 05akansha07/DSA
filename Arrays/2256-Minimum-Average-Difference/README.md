# 2256. Minimum Average Difference

**Difficulty:** Medium

**Topics:** Array, Prefix Sum

**Language:** C++

## Problem Statement

You are given a 0-indexed integer array `nums` of length $n$.

The **average difference** of the index $i$ is the **absolute difference** between the average of the **first** $i + 1$ elements of `nums` and the average of the **last** $n - i - 1$ elements. Both averages should be **rounded down** to the nearest integer.

Return the index with the **minimum average difference**. If there are multiple such indices, return the **smallest** one.

**Note:**

* The **absolute difference** of two numbers is the absolute value of their difference.

* The **average** of $n$ elements is the **sum** of the $n$ elements divided (**integer division**) by $n$.

* The average of $0$ elements is considered to be $0$.

## Examples

### Example 1:

* **Input:** `nums = [2, 5, 3, 9, 5, 3]`

* **Output:** `3`

* **Explanation:**

  * Index `0`: $\vert \lfloor 2 / 1 \rfloor - \lfloor (5 + 3 + 9 + 5 + 3) / 5 \rfloor \vert = \vert 2 - 5 \vert = 3$

  * Index `1`: $\vert \lfloor (2 + 5) / 2 \rfloor - \lfloor (3 + 9 + 5 + 3) / 4 \rfloor \vert = \vert 3 - 5 \vert = 2$

  * Index `2`: $\vert \lfloor (2 + 5 + 3) / 3 \rfloor - \lfloor (9 + 5 + 3) / 3 \rfloor \vert = \vert 3 - 5 \vert = 2$

  * Index `3`: $\vert \lfloor (2 + 5 + 3 + 9) / 4 \rfloor - \lfloor (5 + 3) / 2 \rfloor \vert = \vert 4 - 4 \vert = 0$

  * Index `4`: $\vert \lfloor (2 + 5 + 3 + 9 + 5) / 5 \rfloor - \lfloor 3 / 1 \rfloor \vert = \vert 4 - 3 \vert = 1$

  * Index `5`: $\vert \lfloor (2 + 5 + 3 + 9 + 5 + 3) / 6 \rfloor - 0 \vert = \vert 4 - 0 \vert = 4$

  * The minimum average difference is $0$ at index `3`.

### Example 2:

* **Input:** `nums = [0]`

* **Output:** `0`

* **Explanation:**

  * The only index is `0`, yielding $\vert \lfloor 0 / 1 \rfloor - 0 \vert = 0$.

## Constraints

* $1 \le \text{nums.length} \le 10^5$

* $0 \le \text{nums}[i] \le 10^5$

## Intuition & Approach

### Two-Pass Running Prefix Sum (Constant Space)

Instead of allocating an auxiliary prefix sum array of size $N$, we can compute both the left and right partition sums on the fly using two scalar accumulators:

1. **Total Sum Precomputation:**

   * Compute `totalSum` across the entire array in a first pass using a 64-bit integer (`long long`) to prevent overflow (since maximum sum is $10^5 \times 10^5 = 10^{10} > 2^{31} - 1$).

2. **Running Partition Evaluation:**

   * Maintain `prefixSum` (the sum of the first $i + 1$ elements) as we iterate $i$ from $0$ to $n - 1$.

   * The sum of the remaining $n - i - 1$ elements on the right is immediately given by:

     $$\text{suffixSum} = \text{totalSum} - \text{prefixSum}$$

   * Compute the floored integer averages for both halves:

     $$\text{leftAvg} = \left\lfloor \frac{\text{prefixSum}}{i + 1} \right\rfloor$$

     $$\text{rightAvg} = \begin{cases} 0 & \text{if } n - i - 1 = 0 \\ \left\lfloor \frac{\text{totalSum} - \text{prefixSum}}{n - i - 1} \right\rfloor & \text{otherwise} \end{cases}$$

   * Guarding against division by zero when $i = n - 1$ (`rightCount == 0`) directly implements the rule that the average of $0$ elements is $0$.

3. **Tie-Breaking:**

   * Update `bestIdx = i` strictly when `diff < minDiff`. Because $i$ is traversed in ascending order, strict inequality ensures that the smallest index is retained in case of ties.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Two linear passes over the array of length $N$, each performing $\mathcal{O}(1)$ arithmetic operations per element.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses only scalar 64-bit and 32-bit integer variables without extra array allocations.

## C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minimumAverageDifference(const vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }

        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIdx = 0;

        for (int i = 0; i < n; i++) {
            prefixSum += nums[i];

            long long leftAvg = prefixSum / (i + 1);
            int rightCount = n - i - 1;
            long long rightAvg = (rightCount == 0) ? 0 : (totalSum - prefixSum) / rightCount;

            long long diff = abs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                bestIdx = i;
            }
        }

        return bestIdx;
    }
};

int main() {
    Solution solver;

    // Test Case 1: nums = [2,5,3,9,5,3] -> Expected: 3
    cout << "Test 1: " << solver.minimumAverageDifference({2, 5, 3, 9, 5, 3}) << endl;

    // Test Case 2: nums = [0] -> Expected: 0
    cout << "Test 2: " << solver.minimumAverageDifference({0}) << endl;

    return 0;
}
```
