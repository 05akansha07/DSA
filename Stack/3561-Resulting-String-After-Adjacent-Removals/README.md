# 3561. Resulting String After Adjacent Removals

**Difficulty:** Medium

**Topics:** String, Stack, Simulation

**Language:** C++

## Problem Statement

You are given a string `s` consisting of lowercase English letters.

You must repeatedly perform the following operation while the string `s` has at least two consecutive characters:

* Remove the **leftmost** pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., `'a'` and `'b'`, or `'b'` and `'a'`).

* Shift the remaining characters to the left to fill the gap.

Return the resulting string after no more operations can be performed.

**Note:** Consider the alphabet as circular, thus `'a'` and `'z'` are consecutive.

## Examples

### Example 1:

* **Input:** `s = "abc"`

* **Output:** `"c"`

* **Explanation:**
  * Remove `"ab"` from the string, leaving `"c"` as the remaining string.
  * No further operations are possible. Thus, the resulting string after all possible removals is `"c"`.

### Example 2:

* **Input:** `s = "adcb"`

* **Output:** `""`

* **Explanation:**
  * Remove `"dc"` from the string, leaving `"ab"` as the remaining string.
  * Remove `"ab"` from the string, leaving `""` as the remaining string.
  * No further operations are possible. Thus, the resulting string after all possible removals is `""`.

### Example 3:

* **Input:** `s = "zadb"`

* **Output:** `"db"`

* **Explanation:**
  * Remove `"za"` from the string, leaving `"db"` as the remaining string.
  * No further operations are possible. Thus, the resulting string after all possible removals is `"db"`.

## Constraints

* $1 \le s.\text{length} \le 10^5$

* `s` consists only of lowercase English letters.

## Intuition & Approach

### Stack Simulation via `std::string`

Repeatedly removing the leftmost valid adjacent pair naturally aligns with a **stack-based** traversal from left to right:

1. **Leftmost Reduction Guarantee:**
   * When scanning the string from left to right and maintaining a stack of unresolved characters (`res`), the top of the stack (`res.back()`) represents the character immediately preceding the current character `c` after all valid reductions to its left have already been resolved.
   * Consequently, checking `res.back()` against `c` always identifies and resolves the leftmost reducible adjacent pair first.
   * When a pair is popped, the newly exposed `res.back()` becomes adjacent to the next incoming character, cleanly handling cascading removals (such as `"adcb"` $\to$ `"ab"` $\to$ `""`).

2. **Circular Alphabet Adjacency Check:**
   * Two lowercase English characters `a` and `b` are adjacent in the standard alphabet if their ASCII difference is $1$:
     $$\vert a - b \vert = 1$$
   * To handle circular wrap-around between `'a'` ($97$) and `'z'` ($122$), their absolute difference is:
     $$\vert 97 - 122 \vert = 25$$
   * Thus, `isConsecutive(a, b)` evaluates to `true` if and only if $\vert a - b \vert \in \{1, 25\}$.

3. **Memory Optimization:**
   * Using `std::string` directly as the stack avoids copying characters from a `std::stack<char>` into a result string at the end.
   * Calling `res.reserve(s.size())` upfront prevents dynamic heap reallocations during `push_back` operations.

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N)$
  Where $N$ is the length of the string `s`. Each character is pushed onto `res` once and popped at most once, resulting in amortized $\mathcal{O}(1)$ work per character.

* **Space Complexity:** $\mathcal{O}(N)$ auxiliary space
  In the worst case (when no adjacent characters are consecutive in the alphabet), `res` stores all $N$ characters of the input string.

## C++ Implementation

```cpp
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
private:
    bool isConsecutive(char a, char b) {
        int diff = abs(a - b);
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(const string& s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty() && isConsecutive(res.back(), c)) {
                res.pop_back();
            } else {
                res.push_back(c);
            }
        }

        return res;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abc" -> Expected: "c"
    cout << "Test 1: \"" << solver.resultingString("abc") << "\" | Expected: \"c\"\n";

    // Test Case 2: s = "adcb" -> Expected: ""
    cout << "Test 2: \"" << solver.resultingString("adcb") << "\" | Expected: \"\"\n";

    // Test Case 3: s = "zadb" -> Expected: "db"
    cout << "Test 3: \"" << solver.resultingString("zadb") << "\" | Expected: \"db\"\n";

    return 0;
}
```
