# 1201. Ugly Number III

**Difficulty:** Medium

**Topics:** Math, Binary Search, Combinatorics, Number Theory

**Language:** C++

## Problem Statement

An **ugly number** is a positive integer that is divisible by `a`, `b`, or `c`.

Given four integers `n`, `a`, `b`, and `c`, return the $n^{\text{th}}$ ugly number.

## Examples

### Example 1:

* **Input:** `n = 3`, `a = 2`, `b = 3`, `c = 5`

* **Output:** `4`

* **Explanation:** The ugly numbers are `2, 3, 4, 5, 6, 8, 9, 10...` The 3rd is `4`.

### Example 2:

* **Input:** `n = 4`, `a = 2`, `b = 3`, `c = 4`

* **Output:** `6`

* **Explanation:** The ugly numbers are `2, 3, 4, 6, 8, 9, 10, 12...` The 4th is `6`.

### Example 3:

* **Input:** `n = 5`, `a = 2`, `b = 11`, `c = 13`

* **Output:** `10`

* **Explanation:** The ugly numbers are `2, 4, 6, 8, 10, 11, 12, 13...` The 5th is `10`.

## Constraints

* $1 \le n, a, b, c \le 10^9$

* $1 \le a \times b \times c \le 10^{18}$

* It is guaranteed that the result will be in range $[1, 2 \times 10^9]$.

## Intuition & Approach

### Binary Search on Answer + Principle of Inclusion-Exclusion

1. **Monotonicity of Count Function:**
   Let $F(X)$ be the total number of positive integers $\le X$ that are divisible by $a$, $b$, or $c$.
   Because $F(X)$ is monotonically non-decreasing with respect to $X$, we can binary search for the smallest integer $X \in [1, 2 \times 10^9]$ such that $F(X) \ge n$.

2. **Principle of Inclusion-Exclusion:**
   For any integer $X$, the count of positive multiples of $k$ less than or equal to $X$ is $\lfloor X / k \rfloor$.
   To find the union of sets of multiples of $a$, $b$, and $c$ without double-counting overlaps:
   $$
   F(X) = \left\lfloor \frac{X}{a} \right\rfloor + \left\lfloor \frac{X}{b} \right\rfloor + \left\lfloor \frac{X}{c} \right\rfloor - \left\lfloor \frac{X}{\text{lcm}(a, b)} \right\rfloor - \left\lfloor \frac{X}{\text{lcm}(b, c)} \right\rfloor - \left\lfloor \frac{X}{\text{lcm}(a, c)} \right\rfloor + \left\lfloor \frac{X}{\text{lcm}(a, b, c)} \right\rfloor
   $$

3. **Overflow Prevention:**
   Since $a \times b \times c \le 10^{18}$, pairwise and triple least common multiples (`ab`, `bc`, `ac`, `abc`) fit within 64-bit signed integers (`long long`). Using `1LL` casts before calling `std::lcm` prevents intermediate 32-bit overflow.

4. **Binary Search Bounds:**
   * Search space: $[1, 2 \times 10^9]$.
   * Whenever `countUglyNumbers(mid, a, b, c) >= n`, record `mid` as a candidate answer and shrink the upper bound (`r = mid - 1`) to find the first exact occurrence.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(\log(\max \text{Ans}) + \log(\min(a, b, c)))$
  Precomputing the LCM values using Euclidean GCD takes $\mathcal{O}(\log(\min(a, b, c)))$ time. Binary search over $[1, 2 \times 10^9]$ executes at most $31$ iterations, each performing $\mathcal{O}(1)$ arithmetic operations.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Uses only constant scalar 64-bit integer variables.

## C++ Implementation

```cpp
#include <iostream>
#include <numeric>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    typedef long long ll;
    ll ab, bc, ac, abc;

    ll countUglyNumbers(ll n, ll a, ll b, ll c) {
        ll count = n / a + n / b + n / c;
        count -= n / ab;
        count -= n / bc;
        count -= n / ac;
        count += n / abc;
        return count;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ab = lcm(1LL * a, 1LL * b);
        bc = lcm(1LL * b, 1LL * c);
        ac = lcm(1LL * a, 1LL * c);
        abc = lcm(1LL * ab, 1LL * c);

        ll l = 1;
        ll r = 2e9;
        ll result = 2e9;

        while (l <= r) {
            ll mid = l + (r - l) / 2;
            if (countUglyNumbers(mid, a, b, c) >= n) {
                result = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return static_cast<int>(result);
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 3, a = 2, b = 3, c = 5 -> Expected: 4
    cout << "Test 1: " << solver.nthUglyNumber(3, 2, 3, 5) << endl;

    // Test Case 2: n = 4, a = 2, b = 3, c = 4 -> Expected: 6
    cout << "Test 2: " << solver.nthUglyNumber(4, 2, 3, 4) << endl;

    // Test Case 3: n = 5, a = 2, b = 11, c = 13 -> Expected: 10
    cout << "Test 3: " << solver.nthUglyNumber(5, 2, 11, 13) << endl;

    return 0;
}
```
