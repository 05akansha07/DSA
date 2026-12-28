# 3894. Traffic Signal Color

**Difficulty:** Easy

**Topics:** Math, Simulation

**Language:** C++

## Problem Statement

You are given an integer `timer` representing the remaining time (in seconds) on a traffic signal.

The signal follows these rules:

* If `timer == 0`, the signal is `"Green"`.
* If `timer == 30`, the signal is `"Orange"`.
* If `30 < timer <= 90`, the signal is `"Red"`.

Return the current state of the signal. If none of the above conditions are met, return `"Invalid"`.

## Examples

### Example 1:

* **Input:** `timer = 60`
* **Output:** `"Red"`
* **Explanation:** Since `timer = 60`, and $30 < \text{timer} \le 90$, the answer is `"Red"`.

### Example 2:

* **Input:** `timer = 5`
* **Output:** `"Invalid"`
* **Explanation:** Since `timer = 5`, it does not satisfy any of the given conditions, so the answer is `"Invalid"`.

## Constraints

* $0 \le \text{timer} \le 1000$

## Intuition & Approach

### Direct Conditional Branching

Since the problem specifies mutually exclusive rules based on the value of `timer`, a straightforward sequence of conditional checks handles every case cleanly with early returns:

1. **Exact Point Checks:**
   * If `timer == 0`, return `"Green"`.
   * If `timer == 30`, return `"Orange"`.
2. **Range Check:**
   * If `timer > 30 && timer <= 90`, return `"Red"`.
3. **Default Fallback:**
   * For all remaining values ($1 \le \text{timer} \le 29$ or $\text{timer} > 90$), return `"Invalid"`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(1)$
  Executes at most three simple integer comparisons.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  No additional memory or data structures are allocated.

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
    string trafficSignal(int timer) {
        if (timer == 0) {
            return "Green";
        }
        if (timer == 30) {
            return "Orange";
        }
        if (timer > 30 && timer <= 90) {
            return "Red";
        }
        return "Invalid";
    }
};

int main() {
    Solution solver;

    // Test Case 1: timer = 60 -> Expected: "Red"
    cout << "Test 1: \"" << solver.trafficSignal(60) << "\"\n";

    // Test Case 2: timer = 5 -> Expected: "Invalid"
    cout << "Test 2: \"" << solver.trafficSignal(5) << "\"\n";

    // Test Case 3: timer = 0 -> Expected: "Green"
    cout << "Test 3: \"" << solver.trafficSignal(0) << "\"\n";

    // Test Case 4: timer = 30 -> Expected: "Orange"
    cout << "Test 4: \"" << solver.trafficSignal(30) << "\"\n";

    return 0;
}
```
