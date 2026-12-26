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
    vector<int> toggleLightBulbs(const vector<int>& bulbs) {
        bool isOn[101] = {false};
        for (int b : bulbs) {
            isOn[b] = !isOn[b];
        }

        vector<int> result;
        for (int i = 1; i <= 100; i++) {
            if (isOn[i]) {
                result.push_back(i);
            }
        }
        return result;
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

    // Test Case 1: [10,30,20,10] -> Expected: [20,30]
    cout << "Test 1: ";
    printVec(solver.toggleLightBulbs({10, 30, 20, 10}));
    cout << " \n";

    // Test Case 2: [100,100] -> Expected: []
    cout << "Test 2: ";
    printVec(solver.toggleLightBulbs({100, 100}));
    cout << " \n";

    return 0;
}
