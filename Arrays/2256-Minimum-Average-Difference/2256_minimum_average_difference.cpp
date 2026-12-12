#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minimumAverageDifference(const vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }

        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIdx = 0;

        for (int i = 0; i < n; i++) {
            prefixSum += nums[i];

            long long leftAvg = prefixSum / (i + 1);
            int rightCount = n - i - 1;
            long long rightAvg = (rightCount == 0) ? 0 : (totalSum - prefixSum) / rightCount;

            long long diff = abs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                bestIdx = i;
            }
        }

        return bestIdx;
    }
};

int main() {
    Solution solver;

    // Test Case 1: nums = [2,5,3,9,5,3] -> Expected: 3
    cout << "Test 1: " << solver.minimumAverageDifference({2, 5, 3, 9, 5, 3}) << endl;

    // Test Case 2: nums = [0] -> Expected: 0
    cout << "Test 2: " << solver.minimumAverageDifference({0}) << endl;

    return 0;
}
