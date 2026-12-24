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
