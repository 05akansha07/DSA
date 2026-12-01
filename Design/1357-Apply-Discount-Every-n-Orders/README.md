# 1357. Apply Discount Every n Orders

**Difficulty:** Medium

**Topics:** Array, Hash Table, Design, Simulation

**Language:** C++

## Problem Statement

There is a supermarket that is frequented by many customers. The products sold at the supermarket are represented as two parallel integer arrays `products` and `prices`, where the $i^{\text{th}}$ product has an ID of `products[i]` and a price of `prices[i]`.

When a customer is paying, their bill is represented as two parallel integer arrays `product` and `amount`, where the $j^{\text{th}}$ product they purchased has an ID of `product[j]`, and `amount[j]` is how much of the product they bought. Their subtotal is calculated as the sum of each `amount[j] * (price of the jth product)`.

The supermarket decided to have a sale. Every $n^{\text{th}}$ customer paying for their groceries will be given a percentage discount. The discount amount is given by `discount`, where they will be given `discount` percent off their subtotal. More formally, if their subtotal is `bill`, then they would actually pay:

$$
\text{bill} \times \left(\frac{100 - \text{discount}}{100}\right)
$$

Implement the `Cashier` class:

* `Cashier(int n, int discount, int[] products, int[] prices)` Initializes the object with `n`, the `discount`, and the `products` and their `prices`.

* `double getBill(int[] product, int[] amount)` Returns the final total of the bill with the discount applied (if any). Answers within $10^{-5}$ of the actual value will be accepted.

## Examples

### Example 1:

* **Input:**
  ```text
  ["Cashier","getBill","getBill","getBill","getBill","getBill","getBill","getBill"]
  [[3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]],[[1,2],[1,2]],[[3,7],[10,10]],[[1,2,3,4,5,6,7],[1,1,1,1,1,1,1]],[[4],[10]],[[7,3],[10,10]],[[7,5,3,1,6,4,2],[10,10,10,9,9,9,7]],[[2,3,5],[5,3,2]]]
  ```

* **Output:**
  `[null, 500.0, 4000.0, 800.0, 4000.0, 4000.0, 7350.0, 2500.0]`

* **Explanation:**
  * `Cashier cashier = new Cashier(3, 50, [1,2,3,4,5,6,7], [100,200,300,400,300,200,100]);`
  * `cashier.getBill([1,2], [1,2])` $\to$ $1 \times 100 + 2 \times 200 = 500.0$ (1st customer, no discount).
  * `cashier.getBill([3,7], [10,10])` $\to$ $10 \times 300 + 10 \times 100 = 4000.0$ (2nd customer, no discount).
  * `cashier.getBill([1,2,3,4,5,6,7], [1,1,1,1,1,1,1])` $\to$ $1600 \times 0.5 = 800.0$ (3rd customer, $50\%$ discount).
  * `cashier.getBill([4], [10])` $\to$ $4000.0$ (4th customer, no discount).
  * `cashier.getBill([7,3], [10,10])` $\to$ $4000.0$ (5th customer, no discount).
  * `cashier.getBill([7,5,3,1,6,4,2], [10,10,10,9,9,9,7])` $\to$ $14700 \times 0.5 = 7350.0$ (6th customer, $50\%$ discount).
  * `cashier.getBill([2,3,5], [5,3,2])` $\to$ $2500.0$ (7th customer, no discount).

## Constraints

* $1 \le n \le 10^4$
* $0 \le \text{discount} \le 100$
* $1 \le \text{products.length} \le 200$
* $\text{prices.length} == \text{products.length}$
* $1 \le \text{products}[i] \le 200$
* $1 \le \text{prices}[i] \le 1000$
* The elements in `products` are unique.
* $1 \le \text{product.length} \le \text{products.length}$
* $\text{amount.length} == \text{product.length}$
* `product[j]` exists in `products`.
* $1 \le \text{amount}[j] \le 1000$
* The elements of `product` are unique.
* At most $1000$ calls will be made to `getBill`.
* Answers within $10^{-5}$ of the actual value will be accepted.

## Intuition & Approach

### Direct-Access Lookup Array & State Tracking

1. **Direct Addressing over Hash Maps:**
   * Since product IDs are guaranteed to lie within $[1, 200]$, a fixed-size stack array `int priceMap[201]` provides $\mathcal{O}(1)$ worst-case lookup with zero hashing overhead or dynamic heap allocations.
   * During initialization, map each `products[i]` directly to `prices[i]`.

2. **Precomputing Discount Multiplier:**
   * Precompute the floating-point multiplier once in the constructor:
     $$\text{discountFactor} = \frac{100.0 - \text{discount}}{100.0}$$
   * This avoids repeated division operations on every discounted checkout.

3. **Customer Cycle Tracking & Bill Computation:**
   * Accumulate `subtotal` using a 64-bit integer (`long long`) to prevent any intermediate overflow when summing item costs.
   * Increment `customerCount` on each `getBill` call.
   * Whenever `customerCount == n`, reset `customerCount = 0` and return `subtotal * discountFactor`; otherwise, return `subtotal` directly.

## Complexity Analysis

* **Time Complexity:**
  * **Constructor:** $\mathcal{O}(P)$, where $P$ is the number of products ($P \le 200$).
  * **`getBill`:** $\mathcal{O}(M)$, where $M$ is the number of distinct items in the customer's cart ($M \le P \le 200$).
* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space  
  Uses a fixed-size lookup array of $201$ integers regardless of input size.

## C++ Implementation

```cpp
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
```
