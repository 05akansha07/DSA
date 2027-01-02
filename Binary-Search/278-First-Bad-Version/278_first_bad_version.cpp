#include <iostream>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

// Mock API for local testing
int g_badVersion = 1;
bool isBadVersion(int version) {
    return version >= g_badVersion;
}

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;
            if (isBadVersion(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 5, bad = 4 -> Expected: 4
    g_badVersion = 4;
    cout << "Test 1: " << solver.firstBadVersion(5) << " \n";

    // Test Case 2: n = 1, bad = 1 -> Expected: 1
    g_badVersion = 1;
    cout << "Test 2: " << solver.firstBadVersion(1) << " \n";

    return 0;
}
