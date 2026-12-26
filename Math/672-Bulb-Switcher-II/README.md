# 672. Bulb Switcher II

**Difficulty:** Medium

**Topics:** Math, Bit Manipulation, Depth-First Search, Breadth-First Search

**Language:** C++

## Problem Statement

There is a room with $n$ bulbs labeled from $1$ to $n$ that all are turned on initially, and four buttons on the wall. Each of the four buttons has a different functionality where:

* **Button 1:** Flips the status of all the bulbs.
* **Button 2:** Flips the status of all the bulbs with even labels (i.e., $2, 4, \dots$).
* **Button 3:** Flips the status of all the bulbs with odd labels (i.e., $1, 3, \dots$).
* **Button 4:** Flips the status of all the bulbs with a label $j = 3k + 1$ where $k = 0, 1, 2, \dots$ (i.e., $1, 4, 7, 10, \dots$).

You must make **exactly** `presses` button presses in total. For each press, you may pick any of the four buttons to press.

Given the two integers `n` and `presses`, return the **number of different possible statuses** after performing all `presses` button presses.

## Examples

### Example 1:

* **Input:** `n = 1`, `presses = 1`
* **Output:** `2`
* **Explanation:** Status can be:
  * `[off]` by pressing button 1
  * `[on]` by pressing button 2

### Example 2:

* **Input:** `n = 2`, `presses = 1`
* **Output:** `3`
* **Explanation:** Status can be:
  * `[off, off]` by pressing button 1
  * `[on, off]` by pressing button 2
  * `[off, on]` by pressing button 3

### Example 3:

* **Input:** `n = 3`, `presses = 1`
* **Output:** `4`
* **Explanation:** Status can be:
  * `[off, off, off]` by pressing button 1
  * `[on, off, on]` by pressing button 2
  * `[off, on, off]` by pressing button 3
  * `[off, on, on]` by pressing button 4

## Constraints

* $1 \le n \le 1000$
* $0 \le \text{presses} \le 1000$

## Intuition & Approach

### Mathematical Symmetry & Parity Reduction

1. **Order Doesn't Matter & Self-Inverse Buttons:**
   Every button press is a bitwise XOR operation. Therefore:
   * The order in which buttons are pressed does not affect the final state.
   * Pressing the same button twice cancels out ($B_i \oplus B_i = 0$). Only the **parity** (even/odd count) of each button's presses matters.

2. **Button Dependency:**
   Notice that pressing Button 2 (even labels) and Button 3 (odd labels) together flips *all* bulbs, which is identical to pressing Button 1:
   $$B_1 = B_2 \oplus B_3$$
   Consequently, the entire state space is spanned by just **3 independent operations** (e.g., $B_2, B_3, B_4$), meaning there are at most $2^3 = 8$ distinct bulb configurations possible regardless of how large $n$ or `presses` are.

3. **Periodicity of Bulbs (Only the First 3 Bulbs Matter):**
   Because the buttons operate modulo $2$ and modulo $3$, their combined period is $\text{lcm}(2, 3) = 6$. Even further, the status of bulbs $4, 5, 6, \dots$ is uniquely determined by the statuses of the first $3$ bulbs ($1, 2, 3$):
   * Bulb $1 \equiv \text{Bulb } 7 \pmod 6$
   * Bulb $2 \equiv \text{Bulb } 4 \equiv \text{Bulb } 6 \pmod 6$ (wait—carefully: $B_1, B_2, B_3$ behave with period $2$ and $B_4$ behaves with period $3$, so knowing bulbs $1, 2, 3$ uniquely determines the parity vector $(b_1, b_2, b_3, b_4)$ up to $B_1 = B_2 \oplus B_3$, fixing all bulbs $j > 3$).

4. **Exhaustive Case Analysis:**
   * **`presses == 0`:** No buttons are pressed; only the initial all-on state is possible $\to$ return `1`.
   * **`n == 1`:** Only bulb $1$ exists. It can be either `on` or `off` $\to$ return `2`.
   * **`n == 2`:**
     * With `presses == 1`: Buttons 1, 2, 3 yield `[off, off]`, `[on, off]`, `[off, on]` (Button 4 also yields `[off, on]`) $\to$ return `3`.
     * With `presses >= 2`: All $2^2 = 4$ states of two bulbs are reachable $\to$ return `4`.
   * **`n >= 3`:**
     * With `presses == 1`: Each of the 4 buttons produces a distinct configuration $\to$ return `4`.
     * With `presses == 2`: Out of the $8$ theoretically possible states, the state produced solely by pressing Button 4 (`[off, on, on]`) cannot be achieved in exactly $2$ presses (it requires an odd number of presses modulo the $B_1 = B_2 \oplus B_3$ relation) $\to$ return `7`.
     * With `presses >= 3`: All $2^3 = 8$ configurations are reachable $\to$ return `8`.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(1)$
  Evaluates the closed-form case analysis in constant time.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  No additional memory or data structures are allocated.

## C++ Implementation

```cpp
#include <iostream>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;
        if (n == 1) return 2;
        if (n == 2) return (presses == 1) ? 3 : 4;
        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 1, presses = 1 -> Expected: 2
    cout << "Test 1: " << solver.flipLights(1, 1) << " \n";

    // Test Case 2: n = 2, presses = 1 -> Expected: 3
    cout << "Test 2: " << solver.flipLights(2, 1) << " \n";

    // Test Case 3: n = 3, presses = 1 -> Expected: 4
    cout << "Test 3: " << solver.flipLights(3, 1) << " \n";

    // Test Case 4: n = 3, presses = 2 -> Expected: 7
    cout << "Test 4: " << solver.flipLights(3, 2) << " \n";

    return 0;
}
```
