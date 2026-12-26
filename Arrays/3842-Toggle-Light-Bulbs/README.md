# 3842. Toggle Light Bulbs

**Difficulty:** Easy

**Topics:** Array, Hash Table, Sorting, Simulation

**Language:** C++

## Problem Statement

You are given an array `bulbs` of integers between $1$ and $100$.

There are $100$ light bulbs numbered from $1$ to $100$. All of them are switched **off** initially.

For each element `bulbs[i]` in the array `bulbs`:

* If the `bulbs[i]`-th light bulb is currently off, switch it **on**.
* Otherwise, switch it **off**.

Return the list of integers denoting the light bulbs that are **on** in the end, sorted in ascending order. If no bulb is on, return an empty list.

## Examples

### Example 1:

* **Input:** `bulbs = [10, 30, 20, 10]`
* **Output:** `[20, 30]`
* **Explanation:**
  * Bulb `10` is off $\to$ switch on.
  * Bulb `30` is off $\to$ switch on.
  * Bulb `20` is off $\to$ switch on.
  * Bulb `10` is on $\to$ switch off.
  * In the end, bulbs `20` and `30` remain on.

### Example 2:

* **Input:** `bulbs = [100, 100]`
* **Output:** `[]`
* **Explanation:**
  * Bulb `100` is off $\to$ switch on.
  * Bulb `100` is on $\to$ switch off.
  * No light bulb remains on.

## Constraints

* $1 \le \text{bulbs.length} \le 100$
* $1 \le \text{bulbs}[i] \le 100$

## Intuition & Approach

### Fixed-Size Boolean Toggle Array (Counting-Sort Style)

1. **Direct-Access State Tracking:**
   * Since bulb labels are strictly bounded in $[1, 100]$, a fixed-size stack array `bool isOn[101] = {false}` tracks the exact state of every bulb in $\mathcal{O}(1)$ time without hashing or dynamic allocation.

2. **Toggle Simulation:**
   * Iterate through each bulb index `b` in `bulbs` and invert its current state: `isOn[b] = !isOn[b]`.
   * A bulb ends up **on** if and only if it is toggled an **odd** number of times.

3. **Implicit Ascending Order Collection:**
   * Scan the `isOn` array from index $1$ to $100$ in ascending order.
   * Append every index $i$ where `isOn[i]` is `true` directly to `result`. This guarantees the output is sorted in ascending order without calling `std::sort`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N + M)$
  Where $N = \text{bulbs.length}$ and $M = 100$ is the fixed number of light bulbs. Since $M$ is constant, the runtime scales linearly as $\mathcal{O}(N)$.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses a fixed-size boolean array of $101$ elements regardless of input size (excluding the returned `result` vector).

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
    vector<int> toggleLightBulbs(const vector<int>& bulbs) {
        bool isOn[101] = {false};
        for (int b : bulbs) {
            isOn[b] = !isOn[b];
        }

        vector<int> result;
        for (int i = 1; i <= 100; i++) {
            if (isOn[i]) {
                result.push_back(i);
            }
        }
        return result;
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

    // Test Case 1: [10,30,20,10] -> Expected: [20,30]
    cout << "Test 1: ";
    printVec(solver.toggleLightBulbs({10, 30, 20, 10}));
    cout << " \n";

    // Test Case 2: [100,100] -> Expected: []
    cout << "Test 2: ";
    printVec(solver.toggleLightBulbs({100, 100}));
    cout << " \n";

    return 0;
}
```
