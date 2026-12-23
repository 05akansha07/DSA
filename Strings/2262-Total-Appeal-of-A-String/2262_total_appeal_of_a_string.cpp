#include <iostream>
#include <string>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26,-1);
        int n = s.size();
        long long result = 0;
      
        for(int i = 0 ;i < n; i++){
            int ch = s[i] -'a';
            int lastStart = i - last[ch];
            int rightEnd = n - i;
          
            result += 1LL * lastStart * rightEnd;
            last[ch] = i; 
        }
        return result;
    }
};

int main() {
    Solution solver;

    // Test Case 1: "abbca" -> Expected: 28
    cout << "Test 1: " << solver.appealSum("abbca") << " \n";

    // Test Case 2: "code" -> Expected: 20
    cout << "Test 2: " << solver.appealSum("code") << " \n";

    return 0;
}
