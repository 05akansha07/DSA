#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26,0);
        for(char &ch : s){
            freq[ch - 'a']++;
        }
        sort(begin(freq),end(freq));
        return accumulate(begin(freq),end(freq)-k,0);
    }
};

int main() {
    Solution solver;

    // Test Case 1: s = "abc", k = 2 -> Expected: 1
    cout << "Test 1: " << solver.minDeletion("abc", 2) << "\n";

    // Test Case 2: s = "aabb", k = 2 -> Expected: 0
    cout << "Test 2: " << solver.minDeletion("aabb", 2) << "\n";

    // Test Case 3: s = "yyyzz", k = 1 -> Expected: 2
    cout << "Test 3: " << solver.minDeletion("yyyzz", 1) << "\n";

    return 0;
}
