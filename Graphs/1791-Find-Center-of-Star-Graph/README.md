# 1791. Find Center of Star Graph

**Difficulty:** Easy

**Topics:** Graph

**Language:** C++

## Problem Statement

There is an undirected **star graph** consisting of $n$ nodes labeled from $1$ to $n$. A star graph is a graph where there is one **center** node and **exactly** $n - 1$ edges that connect the center node with every other node.

You are given a 2D integer array `edges` where each `edges[i] = [ui, vi]` indicates that there is an edge between the nodes $u_i$ and $v_i$. Return the **center** of the given star graph.

## Examples

### Example 1:

* **Input:** `edges = [[1, 2], [2, 3], [4, 2]]`

* **Output:** `2`

* **Explanation:** Node `2` is connected to every other node, so `2` is the center.

### Example 2:

* **Input:** `edges = [[1, 2], [5, 1], [1, 3], [1, 4]]`

* **Output:** `1`

## Constraints

* $3 \le n \le 10^5$

* $\text{edges.length} == n - 1$

* $\text{edges}[i].\text{length} == 2$

* $1 \le u_i, v_i \le n$

* $u_i \ne v_i$

* The given `edges` represent a valid star graph.

## Intuition & Approach

### Constant-Time First-Two-Edges Comparison

1. **Star Graph Property:**

   * In a valid star graph, the **center** node is connected to every other node, meaning it must appear in **every single edge** in `edges`.

   * Every non-center (leaf) node has a degree of exactly $1$, meaning it appears in **only one** edge.

2. **Checking Only the First Two Edges:**

   * Since $n \ge 3$, there are at least $n - 1 \ge 2$ edges in `edges`.

   * The unique node shared between `edges[0]` and `edges[1]` is guaranteed to be the center of the star graph.

   * Compare `edges[0][0]` against both endpoints of `edges[1]` (`edges[1][0]` and `edges[1][1]`):

     * If it matches either one, `edges[0][0]` is the center.

     * Otherwise, `edges[0][1]` must be the center.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(1)$

  Inspects only the first two edges and performs at most two integer comparisons regardless of $n$.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space

  Uses only constant references to the first two edges without allocating any degree arrays or hash maps.

## C++ Implementation

```cpp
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
    int findCenter(const vector<vector<int>>& edges) {
        const vector<int>& first = edges[0];
        const vector<int>& second = edges[1];
        if (first[0] == second[0] || first[0] == second[1]) {
            return first[0];
        }
        return first[1];
    }
};

int main() {
    Solution solver;

    // Test Case 1: [[1,2],[2,3],[4,2]] -> Expected: 2
    cout << "Test 1: " << solver.findCenter({{1, 2}, {2, 3}, {4, 2}}) << "\n";

    // Test Case 2: [[1,2],[5,1],[1,3],[1,4]] -> Expected: 1
    cout << "Test 2: " << solver.findCenter({{1, 2}, {5, 1}, {1, 3}, {1, 4}}) << "\n";

    return 0;
}
```
