#include <iostream>
#include <string>
#include <cmath>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
private:
    bool isConsecutive(char a, char b) {
        int diff = abs(a - b);
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(const string& s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty() && isConsecutive(res.back(), c)) {
                res.pop_back();
            } else {
                res.push_back(c);
            }
        }

        return res;
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abc" -> Expected: "c"
    cout << "Test 1: \"" << solver.resultingString("abc") << "\" | Expected: \"c\"\n";

    // Test Case 2: s = "adcb" -> Expected: ""
    cout << "Test 2: \"" << solver.resultingString("adcb") << "\" | Expected: \"\"\n";

    // Test Case 3: s = "zadb" -> Expected: "db"
    cout << "Test 3: \"" << solver.resultingString("zadb") << "\" | Expected: \"db\"\n";

    return 0;
}
