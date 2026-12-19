#include <iostream>
#include <vector>
#include <string>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    bool isPrefixString(const string& s, const vector<string>& words) {
        size_t idx = 0;
        for (const string& w : words) {
            for (char c : w) {
                if (idx == s.size() || s[idx] != c) {
                    return false;
                }
                idx++;
            }
            if (idx == s.size()) {
                return true;
            }
        }
        return false;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: true (1)
    cout << "Test 1: "
         << solver.isPrefixString("iloveleetcode", {"i", "love", "leetcode", "apples"})
         << " \n";

    // Test Case 2 -> Expected: false (0)
    cout << "Test 2: "
         << solver.isPrefixString("iloveleetcode", {"apples", "i", "love", "leetcode"})
         << " \n";

    // Test Case 3 (mid-word cutoff) -> Expected: false (0)
    cout << "Test 3: "
         << solver.isPrefixString("ilove", {"i", "loveleetcode"})
         << " \n";

    return 0;
}
