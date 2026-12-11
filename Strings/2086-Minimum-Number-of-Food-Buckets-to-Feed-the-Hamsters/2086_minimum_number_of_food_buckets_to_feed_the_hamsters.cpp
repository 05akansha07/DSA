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
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int count = 0;
        for(int i = 0; i < n; i++){
            if(hamsters[i] == 'H' ){
                if(i+1 < n && hamsters[i+1] == '.'){
                    i += 2;
                    count++;
                }
                else if(hamsters[i-1] == '.' && i-1 >=0){
                    count++;
                }
                else{
                    return -1;
                }
            }
        }
        return count;
    }
};

int main() {
    Solution solver;

    // Test Case 1: hamsters = "H..H" -> Expected: 2
    cout << "Test 1: " << solver.minimumBuckets("H..H") << " | Expected: 2\n";

    // Test Case 2: hamsters = ".H.H." -> Expected: 1
    cout << "Test 2: " << solver.minimumBuckets(".H.H.") << " | Expected: 1\n";

    // Test Case 3: hamsters = ".HHH." -> Expected: -1
    cout << "Test 3: " << solver.minimumBuckets(".HHH.") << " | Expected: -1\n";

    return 0;
}
