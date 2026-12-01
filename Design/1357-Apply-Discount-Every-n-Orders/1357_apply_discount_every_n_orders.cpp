#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

static const int fast_io = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Cashier {
private:
    int n;
    int customerCount;
    double discountFactor;
    int priceMap[201];

public:
    Cashier(int n, int discount, const vector<int>& products, const vector<int>& prices)
        : n(n), customerCount(0), discountFactor((100.0 - discount) / 100.0) {
        for (int i = 0; i <= 200; i++) {
            priceMap[i] = 0;
        }
        int pSize = products.size();
        for (int i = 0; i < pSize; i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        long long subtotal = 0;
        int m = product.size();
        for (int j = 0; j < m; j++) {
            subtotal += 1LL * priceMap[product[j]] * amount[j];
        }

        customerCount++;
        if (customerCount == n) {
            customerCount = 0;
            return subtotal * discountFactor;
        }
        return static_cast<double>(subtotal);
    }
};

int main() {
    Cashier cashier(3, 50, {1, 2, 3, 4, 5, 6, 7}, {100, 200, 300, 400, 300, 200, 100});

    cout << fixed << setprecision(1);
    cout << "Bill 1: " << cashier.getBill({1, 2}, {1, 2}) << " | Expected: 500.0\n";
    cout << "Bill 2: " << cashier.getBill({3, 7}, {10, 10}) << " | Expected: 4000.0\n";
    cout << "Bill 3: " << cashier.getBill({1, 2, 3, 4, 5, 6, 7}, {1, 1, 1, 1, 1, 1, 1}) << " | Expected: 800.0\n";
    cout << "Bill 4: " << cashier.getBill({4}, {10}) << " | Expected: 4000.0\n";
    cout << "Bill 5: " << cashier.getBill({7, 3}, {10, 10}) << " | Expected: 4000.0\n";
    cout << "Bill 6: " << cashier.getBill({7, 5, 3, 1, 6, 4, 2}, {10, 10, 10, 9, 9, 9, 7}) << " | Expected: 7350.0\n";
    cout << "Bill 7: " << cashier.getBill({2, 3, 5}, {5, 3, 2}) << " | Expected: 2500.0\n";

    return 0;
}
