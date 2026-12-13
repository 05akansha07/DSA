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
    bool matchReplacement(const string& s, const string& sub, const vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};
        for (const auto& m : mappings) {
            canReplace[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool matched = true;
            for (int j = 0; j < m; j++) {
                unsigned char orig = sub[j];
                unsigned char target = s[i + j];
                if (orig != target && !canReplace[orig][target]) {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};

int main() {
    Solution solver;

    // Test Case 1 -> Expected: true (1)
    cout << "Test 1: "
         << solver.matchReplacement("fool3e7bar", "leet", {{'e', '3'}, {'t', '7'}, {'t', '8'}})
         << endl;

    // Test Case 2 -> Expected: false (0)
    cout << "Test 2: "
         << solver.matchReplacement("fooleetbar", "f00l", {{'o', '0'}})
         << endl;

    // Test Case 3 -> Expected: true (1)
    cout << "Test 3: "
         << solver.matchReplacement("Fool33tbaR", "leetd", {{'e', '3'}, {'t', '7'}, {'t', '8'}, {'d', 'b'}, {'p', 'b'}})
         << endl;

    return 0;
}
