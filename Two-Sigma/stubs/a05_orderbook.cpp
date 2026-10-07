// A05. Orderbook (backlog of orders)
//
// orders[i] = [price, amount, type] (type 0 = buy, 1 = sell), processed in order.
//   - A buy order is matched against the lowest-priced sell in the backlog
//     while that sell's price <= the buy price.
//   - A sell order is matched against the highest-priced buy in the backlog
//     while that buy's price >= the sell price.
//   - Matching removes min(amounts) from both sides. Any unmatched remainder of
//     the incoming order joins the backlog.
// Return the total amount left in the backlog, modulo 1e9+7.
//
// Input:  T, then T test cases, each: n, then n lines "price amount type".
// Output: one line per test case with the answer.
// Constraints: 0 <= n <= 1e5, sum of n <= 2e5, 1 <= price, amount <= 1e9.
#include <bits/stdc++.h>
using namespace std;

int getNumberOfBacklogOrders(const vector<vector<int>>& orders) {
    // your code here
    return 0;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> orders(n, vector<int>(3));
        for (auto& o : orders) {
            cin >> o[0] >> o[1] >> o[2];
        }
        cout << getNumberOfBacklogOrders(orders) << "\n";
    }
}
#endif
