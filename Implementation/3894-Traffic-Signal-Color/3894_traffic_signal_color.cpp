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
    cout << "Test 1: \"" << solver.trafficSignal(60) << "\n";

    // Test Case 2: timer = 5 -> Expected: "Invalid"
    cout << "Test 2: \"" << solver.trafficSignal(5) << "\n";

    // Test Case 3: timer = 0 -> Expected: "Green"
    cout << "Test 3: \"" << solver.trafficSignal(0) << "\n";

    // Test Case 4: timer = 30 -> Expected: "Orange"
    cout << "Test 4: \"" << solver.trafficSignal(30) << "\n";

    return 0;
}
