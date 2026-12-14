#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> pos;
        pos.reserve(n * 2);

        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = pos[oldVal];
            nums[idx] = newVal;
            pos[newVal] = idx;
            pos.erase(oldVal);
        }

        return nums;
    }
};

void printVec(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i] << (i + 1 < v.size() ? "," : "");
    }
    cout << "]";
}

int main() {
    Solution solver;

    // Test Case 1: nums = [1,2,4,6], operations = [[1,3],[4,7],[6,1]] -> Expected: [3,2,7,1]
    vector<int> nums1 = {1, 2, 4, 6};
    printVec(solver.arrayChange(nums1, {{1, 3}, {4, 7}, {6, 1}}));
    cout << endl;

    // Test Case 2: nums = [1,2], operations = [[1,3],[2,1],[3,2]] -> Expected: [2,1]
    vector<int> nums2 = {1, 2};
    printVec(solver.arrayChange(nums2, {{1, 3}, {2, 1}, {3, 2}}));
    cout << endl;

    return 0;
}
