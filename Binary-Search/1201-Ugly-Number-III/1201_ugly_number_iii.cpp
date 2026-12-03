
#include <iostream>
#include <numeric>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    typedef long long ll;
    ll ab,bc,ac,abc;
    ll countUglyNumbers(ll n, ll a, ll b, ll c){
        ll count = n/a + n/b + n/c;
        count -= n/ab;
        count -= n/bc;
        count -= n/ac;
        count += n/abc;
        return count;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        ab = lcm(1LL * a, 1LL * b);
        bc = lcm(1LL * b, 1LL * c);
        ac = lcm(1LL * a, 1LL * c);
        abc = lcm(1LL * ab, 1LL * c);
        ll l = 1;
        ll r = 2e9;
        ll result = 2e9;
        while(l <= r){
            ll mid = l + (r-l)/2;
            if(countUglyNumbers(mid,a,b,c) >= n){
                result = mid;
                r = mid - 1;
            }
            else{
                l = mid + 1;
            }
        }
        return result;
    }
};

int main() {
    Solution solver;

    // Test Case 1: n = 3, a = 2, b = 3, c = 5 -> Expected: 4
    cout << "Test 1: " << solver.nthUglyNumber(3, 2, 3, 5) << endl;

    // Test Case 2: n = 4, a = 2, b = 3, c = 4 -> Expected: 6
    cout << "Test 2: " << solver.nthUglyNumber(4, 2, 3, 4) << endl;

    // Test Case 3: n = 5, a = 2, b = 11, c = 13 -> Expected: 10
    cout << "Test 3: " << solver.nthUglyNumber(5, 2, 11, 13) << endl;

    return 0;
}
