# 3360. Stone Removal Game

**Difficulty:** Easy  
**Topics:** Math, Simulation  
**Language:** C++

## Problem Statement

Alice and Bob are playing a game where they take turns removing stones from a pile, with Alice going first.

* Alice starts by removing exactly $10$ stones on her first turn.
* For each subsequent turn, each player removes exactly $1$ fewer stone than the previous opponent.

The player who cannot make a move loses the game.

Given a positive integer `n`, return `true` if Alice wins the game and `false` otherwise.

## Examples

### Example 1:

* **Input:** `n = 12`
* **Output:** `true`
* **Explanation:**
  * Alice removes $10$ stones on her first turn, leaving $2$ stones for Bob.
  * Bob needs to remove $9$ stones, which is impossible ($2 < 9$), so Alice wins.

### Example 2:

* **Input:** `n = 1`
* **Output:** `false`
* **Explanation:**
  * Alice cannot remove $10$ stones on her first turn ($1 < 10$), so Alice loses.

## Constraints

* $1 \le n \le 50$

## Intuition & Approach

### Turn-by-Turn Simulation

Because the rules dictate exact deterministic moves on every turn ($10, 9, 8, \dots, 1$) without any branching player choices, we can simulate the game directly until the remaining pile is smaller than the required move size:

1. **State Tracking:**
   * `stonesToRemove`: Starts at $10$ and decrements by $1$ after every valid turn.
   * `aliceTurn`: A boolean flag initialized to `true` indicating whose turn it currently is (`true` = Alice, `false` = Bob).

2. **Simulation Loop:**
   * While `n >= stonesToRemove`:
     * Subtract `stonesToRemove` from `n`.
     * Decrement `stonesToRemove--`.
     * Toggle the active player: `aliceTurn = !aliceTurn`.

3. **Winner Determination:**
   * When the loop terminates (`n < stonesToRemove`), the current player (`aliceTurn`) cannot make the required move and therefore **loses**.
   * Consequently, Alice wins if and only if it is Bob's turn when the game halts (`!aliceTurn`).

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(1)$  
  The game can last at most $10$ turns (since $10 + 9 + \dots + 1 = 55 > 50$), so the `while` loop executes at most $10$ iterations regardless of $n$.
* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space  
  Uses only two scalar state variables (`stonesToRemove` and `aliceTurn`).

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
    bool canAliceWin(int n) {
        int stonesToRemove = 10;
        bool aliceTurn = true;

        while (n >= stonesToRemove) {
            n -= stonesToRemove;
            stonesToRemove--;
            aliceTurn = !aliceTurn;
        }

        // The player whose turn it is when n < stonesToRemove loses
        return !aliceTurn;
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 12 -> Expected: 1 (true)
    cout << "Test 1: " << solver.canAliceWin(12) << endl;

    // Test Case 2: n = 1 -> Expected: 0 (false)
    cout << "Test 2: " << solver.canAliceWin(1) << endl;

    // Test Case 3: n = 19 (10 + 9) -> Alice takes 10 (9 left), Bob takes 9 (0 left), Alice needs 8 -> Expected: 0 (false)
    cout << "Test 3: " << solver.canAliceWin(19) << endl;

    return 0;
}
```
