# 319. Bulb Switcher

**Difficulty:** Medium

**Topics:** Math, Brainteaser

**Language:** C++

## Problem Statement

There are $n$ bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.

On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the $i^{\text{th}}$ round, you toggle every $i$ bulb. For the $n^{\text{th}}$ round, you only toggle the last bulb.

Return the number of bulbs that are **on** after $n$ rounds.

## Examples

### Example 1:

* **Input:** `n = 3`

* **Output:** `1`

* **Explanation:**
  * Initially: `[off, off, off]`
  * Round 1: `[on, on, on]`
  * Round 2: `[on, off, on]`
  * Round 3: `[on, off, off]`
  Only `1` bulb remains on.

### Example 2:

* **Input:** `n = 0`

* **Output:** `0`

### Example 3:

* **Input:** `n = 1`

* **Output:** `1`

## Constraints

* $0 \le n \le 10^9$

## Intuition & Approach

### Divisor Parity & Perfect Squares

1. **When Does a Bulb Stay On?**
   * Every bulb starts in the **off** state.
   * Bulb $k$ ($1 \le k \le n$) is toggled during round $i$ if and only if $i$ is a divisor of $k$.
   * Therefore, bulb $k$ ends up **on** after $n$ rounds if and only if it is toggled an **odd** number of times — meaning $k$ has an **odd number of positive divisors**.

2. **Pairing Divisors:**
   * Divisors of any positive integer $k$ naturally come in pairs $(d, k / d)$.
   * If $d \ne k / d$, the pair contributes $2$ (even) divisors.
   * The only way a number has an odd number of divisors is if at least one divisor pairs with itself ($d = k / d$), which implies $k = d^2$ — i.e., **$k$ is a perfect square**.

3. **Counting Perfect Squares in $[1, n]$:**
   * The perfect squares less than or equal to $n$ are $1^2, 2^2, 3^2, \dots, m^2$ where $m^2 \le n$.
   * The count of such integers is simply:
     $$\lfloor \sqrt{n} \rfloor$$

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(1)$
  Computes the integer square root directly via standard floating-point math.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  No additional memory is allocated.

## C++ Implementation

```cpp
#include <iostream>
#include <cmath>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int bulbSwitch(int n) {
        return static_cast<int>(sqrt(n));
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 3 -> Expected: 1
    cout << "Test 1: " << solver.bulbSwitch(3) << " | Expected: 1\n";

    // Test Case 2: n = 0 -> Expected: 0
    cout << "Test 2: " << solver.bulbSwitch(0) << " | Expected: 0\n";

    // Test Case 3: n = 1 -> Expected: 1
    cout << "Test 3: " << solver.bulbSwitch(1) << " | Expected: 1\n";

    // Test Case 4: n = 10 -> Expected: 3 (bulbs 1, 4, 9)
    cout << "Test 4: " << solver.bulbSwitch(10) << " | Expected: 3\n";

    return 0;
}
```
