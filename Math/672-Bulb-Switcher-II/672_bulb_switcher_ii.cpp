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
