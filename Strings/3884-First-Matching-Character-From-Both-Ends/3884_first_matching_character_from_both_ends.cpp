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
    int firstMatchingIndex(const string& s) {
        int n = s.size();
        for (int i = 0; i <= n / 2; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abcacbd" -> Expected: 1
    cout << "Test 1: " << solver.firstMatchingIndex("abcacbd") << endl;

    // Test Case 2: s = "abc" -> Expected: 1
    cout << "Test 2: " << solver.firstMatchingIndex("abc") << endl;

    // Test Case 3: s = "abcdab" -> Expected: -1
    cout << "Test 3: " << solver.firstMatchingIndex("abcdab") << endl;

    return 0;
}
