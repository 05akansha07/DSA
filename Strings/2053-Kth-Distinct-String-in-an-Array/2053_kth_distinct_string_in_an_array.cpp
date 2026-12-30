#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    string kthDistinct(const vector<string>& arr, int k) {
        unordered_map<string, int> freq;
        freq.reserve(arr.size());

        for (const string& s : arr) {
            freq[s]++;
        }

        for (const string& s : arr) {
            if (freq[s] == 1) {
                k--;
                if (k == 0) {
                    return s;
                }
            }
        }

        return "";
    }
};

int main() {
    Solution solver;

    // Test Case 1: ["d","b","c","b","c","a"], k = 2 -> Expected: "a"
    cout << "Test 1: \"" << solver.kthDistinct({"d", "b", "c", "b", "c", "a"}, 2)
         << "\" | Expected: \"a\"\n";

    // Test Case 2: ["aaa","aa","a"], k = 1 -> Expected: "aaa"
    cout << "Test 2: \"" << solver.kthDistinct({"aaa", "aa", "a"}, 1)
         << "\" | Expected: \"aaa\"\n";

    // Test Case 3: ["a","b","a"], k = 3 -> Expected: ""
    cout << "Test 3: \"" << solver.kthDistinct({"a", "b", "a"}, 3)
         << "\" | Expected: \"\"\n";

    return 0;
}
