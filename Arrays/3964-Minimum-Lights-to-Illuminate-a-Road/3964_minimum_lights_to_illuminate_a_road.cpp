#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minAdditionalLights(const vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // Convert difference array to prefix coverage
        int curr = 0;
        vector<bool> lit(n, false);
        for (int i = 0; i < n; i++) {
            curr += diff[i];
            if (curr > 0) {
                lit[i] = true;
            }
        }

        // Greedily cover each unlit position with a bulb of radius 1 (width 3)
        int added = 0;
        int i = 0;
        while (i < n) {
            if (!lit[i]) {
                added++;
                i += 3;
            } else {
                i++;
            }
        }

        return added;
    }
};

int main() {
    Solution solver;

    // Test Case 1: [0,0,0,0] -> Expected: 2
    cout << "Test 1: " << solver.minAdditionalLights({0, 0, 0, 0}) << " \n";

    // Test Case 2: [0,0,0,2,0] -> Expected: 1
    cout << "Test 2: " << solver.minAdditionalLights({0, 0, 0, 2, 0}) << " \n";

    // Test Case 3: [1,0,0,0,1] -> Expected: 1 (position 2 is dark)
    cout << "Test 3: " << solver.minAdditionalLights({1, 0, 0, 0, 1}) << "\n";

    return 0;
}
