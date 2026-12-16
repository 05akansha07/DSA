# 1844. Replace All Digits with Characters

**Difficulty:** Easy

**Topics:** String

**Language:** C++

## Problem Statement

You are given a 0-indexed string `s` that has lowercase English letters in its even indices and digits in its odd indices.

You must perform an operation `shift(c, x)`, where `c` is a character and `x` is a digit, that returns the $x^{\text{th}}$ character after `c`.

* For example, `shift('a', 5) = 'f'` and `shift('x', 0) = 'x'`.

For every odd index `i`, you want to replace the digit `s[i]` with the result of the `shift(s[i-1], s[i])` operation.

Return `s` after replacing all digits. It is guaranteed that `shift(s[i-1], s[i])` will never exceed `'z'`.

**Note:** `shift(c, x)` is not a preloaded function, but an operation to be implemented as part of the solution.

## Examples

### Example 1:

* **Input:** `s = "a1c1e1"`

* **Output:** `"abcdef"`

* **Explanation:** The digits are replaced as follows:
  * `s[1]` $\to$ `shift('a', 1) = 'b'`
  * `s[3]` $\to$ `shift('c', 1) = 'd'`
  * `s[5]` $\to$ `shift('e', 1) = 'f'`

### Example 2:

* **Input:** `s = "a1b2c3d4e"`

* **Output:** `"abbdcfdhe"`

* **Explanation:** The digits are replaced as follows:
  * `s[1]` $\to$ `shift('a', 1) = 'b'`
  * `s[3]` $\to$ `shift('b', 2) = 'd'`
  * `s[5]` $\to$ `shift('c', 3) = 'f'`
  * `s[7]` $\to$ `shift('d', 4) = 'h'`

## Constraints

* $1 \le s.\text{length} \le 100$

* `s` consists only of lowercase English letters and digits.

* $\text{shift}(s[i-1], s[i]) \le \text{'z'}$ for all odd indices $i$.

## Intuition & Approach

### In-Place ASCII Arithmetic Transformation

1. **Direct Odd-Index Iteration:**
   * Since letters strictly occupy even indices ($0, 2, 4, \dots$) and digits strictly occupy odd indices ($1, 3, 5, \dots$), we only need to visit odd indices by starting at $i = 1$ and incrementing by $2$ (`i += 2`).

2. **Character Shifting via ASCII Offsets:**
   * The character `s[i]` stores an ASCII digit (`'0'` through `'9'`). Subtracting `'0'` converts the ASCII character to its integer value:
     $$x = s[i] - \text{'0'}$$
   * Because lowercase English letters (`'a'` to `'z'`) occupy contiguous ASCII code points, advancing $x$ characters past `s[i - 1]` is accomplished directly via integer addition:
     $$s[i] = s[i - 1] + (s[i] - \text{'0'})$$
   * Since the problem guarantees the resulting character never exceeds `'z'`, no modular wrap-around or overflow checks are needed.

3. **In-Place Modification:**
   * Modifying the passed-by-value string `s` directly avoids allocating an auxiliary output buffer.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Where $N$ is the length of the string `s`. The loop performs $\lfloor N / 2 \rfloor$ iterations, executing $\mathcal{O}(1)$ arithmetic operations per step.

* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space
  Performs all character replacements in-place within the input string.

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
    string replaceDigits(string s) {
        for (int i = 1; i < (int)s.size(); i += 2) {
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "a1c1e1" -> Expected: "abcdef"
    cout << "Test 1: \"" << solver.replaceDigits("a1c1e1") << "\" | Expected: \"abcdef\"\n";

    // Test Case 2: s = "a1b2c3d4e" -> Expected: "abbdcfdhe"
    cout << "Test 2: \"" << solver.replaceDigits("a1b2c3d4e") << "\" | Expected: \"abbdcfdhe\"\n";

    // Test Case 3: s = "a" -> Expected: "a"
    cout << "Test 3: \"" << solver.replaceDigits("a") << "\" | Expected: \"a\"\n";

    return 0;
}
```
