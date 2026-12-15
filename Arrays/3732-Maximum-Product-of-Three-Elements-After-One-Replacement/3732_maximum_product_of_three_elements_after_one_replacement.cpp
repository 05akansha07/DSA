#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    long long maxProduct(const vector<int>& nums) {
        long long max = 0;
        long long secMax = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            long long val = llabs(1LL * nums[i]);
            if (val > max) {
                secMax = max;
                max = val;
            } else if (val > secMax) {
                secMax = val;
            }
        }

        return max * secMax * 100000LL;
    }
};

int main() {
    Solution solver;

    // Test Case 1: nums = [-5,7,0] -> Expected: 3500000
    cout << "Test 1: " << solver.maxProduct({-5, 7, 0}) << endl;

    // Test Case 2: nums = [-4,-2,-1,-3] -> Expected: 1200000
    cout << "Test 2: " << solver.maxProduct({-4, -2, -1, -3}) << endl;

    // Test Case 3: nums = [0,10,0] -> Expected: 0
    cout << "Test 3: " << solver.maxProduct({0, 10, 0}) << endl;

    return 0;
}
