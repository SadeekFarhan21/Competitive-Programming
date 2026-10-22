// A01. Maximum Drawdown
//
// Given a time series of prices (a list of integers), find the maximum drawdown:
// the largest peak-to-trough decline in price over the sequence.
//
// Example: prices = [1, 9, 6, 7, 5, 8] -> 4 (peak 9, later trough 5).
//
// Rules the tests assume:
//   - Drawdown is an absolute price difference: prices[i] - prices[j] with i < j.
//     The peak must come before the trough (you can't fall from a future peak).
//   - If prices never decline (or n <= 1), the answer is 0. Empty input -> 0.
//   - Equal prices are not a decline.
//
// Input:  T, then T test cases, each: n, then n integers (the line is empty when n = 0).
// Output: one line per test case with the answer.
// Constraints: 0 <= n <= 3e5, sum of n <= 3e5, 1 <= price <= 1e9.
#include <bits/stdc++.h>
using namespace std;

long long maxDrawdown(const vector<int> &prices) {
    // your code here
    if (prices.size() <= 1) {
        return 0;
    }
    int max_profit = INT_MIN;
    int max_price = prices[0];

    for (int i = 1; i < prices.size(); i++) {
        max_price = max(max_price, prices[i]);
        max_profit = max(max_profit, max_price - prices[i]);
    }
    return max_profit;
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
        vector<int> prices(n);
        for (int &x : prices) {
            cin >> x;
        }
        cout << maxDrawdown(prices) << "\n";
    }
}
#endif
