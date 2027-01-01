#include <iostream>
#include <vector>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    int findCenter(const vector<vector<int>>& edges) {
        const vector<int>& first = edges[0];
        const vector<int>& second = edges[1];
        if(first[0]==second[0] || first[0]==second[1]){
            return first[0];
        }
        return first[1];
    }
};

int main() {
    Solution solver;

    // Test Case 1: [[1,2],[2,3],[4,2]] -> Expected: 2
    cout << "Test 1: " << solver.findCenter({{1, 2}, {2, 3}, {4, 2}}) << "\n";

    // Test Case 2: [[1,2],[5,1],[1,3],[1,4]] -> Expected: 1
    cout << "Test 2: " << solver.findCenter({{1, 2}, {5, 1}, {1, 3}, {1, 4}}) << "\n";

    return 0;
}
