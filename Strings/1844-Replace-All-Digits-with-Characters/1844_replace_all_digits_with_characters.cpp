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
    string replaceDigits(string s) {
        for(int i = 1; i < s.size(); i+=2){
            s[i] = s[i-1] + (s[i] - '0');
        }
        return s;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "a1c1e1" -> Expected: "abcdef"
    cout << "Test 1: \"" << solver.replaceDigits("a1c1e1") << "\" | Expected: \"abcdef\"\n";

    // Test Case 2: s = "a1b2c3d4e" -> Expected: "abbdcfdhe"
    cout << "Test 2: \"" << solver.replaceDigits("a1b2c3d4e") << "\" | Expected: \"abbdcfdhe\"\n";

    // Test Case 3: s = "a" -> Expected: "a"
    cout << "Test 3: \"" << solver.replaceDigits("a") << "\" | Expected: \"a\"\n";

    return 0;
}
