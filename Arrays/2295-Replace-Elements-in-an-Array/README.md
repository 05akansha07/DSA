# 2295. Replace Elements in an Array

**Difficulty:** Medium

**Topics:** Array, Hash Table, Simulation

**Language:** C++

## Problem Statement

You are given a 0-indexed array `nums` that consists of $n$ distinct positive integers. Apply $m$ operations to this array, where in the $i^{\text{th}}$ operation you replace the number `operations[i][0]` with `operations[i][1]`.

It is guaranteed that in the $i^{\text{th}}$ operation:

* `operations[i][0]` exists in `nums`.
* `operations[i][1]` does **not** exist in `nums`.

Return the array obtained after applying all the operations.

## Examples

### Example 1:

* **Input:** `nums = [1, 2, 4, 6]`, `operations = [[1,3],[4,7],[6,1]]`

* **Output:** `[3, 2, 7, 1]`

* **Explanation:** We perform the following operations on `nums`:
  * Replace the number $1$ with $3$. `nums` becomes `[3, 2, 4, 6]`.
  * Replace the number $4$ with $7$. `nums` becomes `[3, 2, 7, 6]`.
  * Replace the number $6$ with $1$. `nums` becomes `[3, 2, 7, 1]`.
  * We return the final array `[3, 2, 7, 1]`.

### Example 2:

* **Input:** `nums = [1, 2]`, `operations = [[1,3],[2,1],[3,2]]`

* **Output:** `[2, 1]`

* **Explanation:** We perform the following operations to `nums`:
  * Replace the number $1$ with $3$. `nums` becomes `[3, 2]`.
  * Replace the number $2$ with $1$. `nums` becomes `[3, 1]`.
  * Replace the number $3$ with $2$. `nums` becomes `[2, 1]`.
  * We return the array `[2, 1]`.

## Constraints

* $n == \text{nums.length}$
* $m == \text{operations.length}$
* $1 \le n, m \le 10^5$
* All the values of `nums` are distinct.
* $\text{operations}[i].\text{length} == 2$
* $1 \le \text{nums}[i], \text{operations}[i][0], \text{operations}[i][1] \le 10^6$
* `operations[i][0]` will exist in `nums` when applying the $i^{\text{th}}$ operation.
* `operations[i][1]` will not exist in `nums` when applying the $i^{\text{th}}$ operation.

## Intuition & Approach

### Value-to-Index Hash Map Tracking

1. **Distinctness Invariant:**
   * Initially, all elements in `nums` are distinct.
   * Each operation replaces an existing value `oldVal` with a value `newVal` that is guaranteed not to exist in `nums` at that step.
   * Consequently, the array maintains **100% distinct values** after every single operation, meaning there is always a strict one-to-one bijection between values and their indices.

2. **Avoiding Linear Scans:**
   * Searching for `oldVal` linearly in `nums` for each of the $m$ operations would take $\mathcal{O}(n \cdot m)$ time, resulting in Time Limit Exceeded (TLE) for $n, m = 10^5$.
   * Instead, maintain an `unordered_map<int, int> pos` mapping each current value in `nums` to its index `i`.

3. **In-Place Updates & Map Synchronization:**
   * Pre-allocate hash buckets via `pos.reserve(n * 2)` to prevent rehashing overhead.
   * Populate `pos[nums[i]] = i` in a single pass.
   * For each operation `[oldVal, newVal]`:
     * Retrieve `idx = pos[oldVal]` in $\mathcal{O}(1)$ average time.
     * Update the array directly: `nums[idx] = newVal`.
     * Register the new value's position: `pos[newVal] = idx`.
     * Remove the stale key: `pos.erase(oldVal)`.

*(Note: Since values are bounded by $10^6$, a direct-access array `int pos[1000001]` is also viable as an alternative with deterministic $\mathcal{O}(1)$ worst-case lookup).*

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N + M)$ average
  Building the initial index map takes $\mathcal{O}(N)$ time, and each of the $M$ operations performs $\mathcal{O}(1)$ expected hash table lookups, insertions, and deletions.

* **Space Complexity:** $\mathcal{O}(N)$ auxiliary space
  The hash map stores exactly $N$ key-value pairs at any point in time.

## C++ Implementation

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> pos;
        pos.reserve(n * 2);

        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = pos[oldVal];
            nums[idx] = newVal;
            pos[newVal] = idx;
            pos.erase(oldVal);
        }

        return nums;
    }
};

void printVec(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i] << (i + 1 < v.size() ? "," : "");
    }
    cout << "]";
}

int main() {
    Solution solver;

    // Test Case 1: nums = [1,2,4,6], operations = [[1,3],[4,7],[6,1]] -> Expected: [3,2,7,1]
    vector<int> nums1 = {1, 2, 4, 6};
    printVec(solver.arrayChange(nums1, {{1, 3}, {4, 7}, {6, 1}}));
    cout << endl;

    // Test Case 2: nums = [1,2], operations = [[1,3],[2,1],[3,2]] -> Expected: [2,1]
    vector<int> nums2 = {1, 2};
    printVec(solver.arrayChange(nums2, {{1, 3}, {2, 1}, {3, 2}}));
    cout << endl;

    return 0;
}
```
