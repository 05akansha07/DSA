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
    string longestCommonPrefix(const vector<string>& strs) {
        if (strs.empty()) return "";

        const string& first = strs[0];
        for (size_t i = 0; i < first.size(); i++) {
            char c = first[i];
            for (size_t j = 1; j < strs.size(); j++) {
                if (i == strs[j].size() || strs[j][i] != c) {
                    return first.substr(0, i);
                }
            }
        }

        return first;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: "fl"
    cout << "Test 1: \"" << solver.longestCommonPrefix({"flower", "flow", "flight"}) << "\" | Expected: \"fl\"\n";

    // Test Case 2 -> Expected: ""
    cout << "Test 2: \"" << solver.longestCommonPrefix({"dog", "racecar", "car"}) << "\" | Expected: \"\"\n";

    // Test Case 3 -> Expected: ""
    cout << "Test 3: \"" << solver.longestCommonPrefix({"", "b"}) << "\" | Expected: \"\"\n";

    return 0;
}
