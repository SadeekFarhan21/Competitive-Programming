// B17. Max Drawdown over Every Window (follow-up to A01)
//
// Given prices and a window length k, return the maximum drawdown of every
// contiguous window prices[i..i+k-1], for i = 0 .. n-k. Drawdown is defined as in
// A01: the largest prices[a] - prices[b] with a < b inside the window, or 0.
//
// Example: prices = [1, 9, 6, 7, 5, 8], k = 3
//   [1, 9, 6] -> 3, [9, 6, 7] -> 3, [6, 7, 5] -> 2, [7, 5, 8] -> 2
//   answer = [3, 3, 2, 2]
//
// Rules the tests assume:
//   - 1 <= k <= n. With k = 1 every window's drawdown is 0.
//   - O(n * k) is too slow for the big tests. Aim for O(n log n) or O(n).
//
// Input:  T, then T test cases, each: n and k, then n integers.
// Output: one line per test case with the n-k+1 answers separated by spaces.
// Constraints: 1 <= k <= n <= 1e5, sum of n <= 2e5, 1 <= price <= 1e9.
#include <bits/stdc++.h>
using namespace std;

vector<long long> windowDrawdown(const vector<int> &prices, int k) {
    int answer = INT_MIN;
    int max_price = prices[0];
    for (int i = 1; i < prices.size(); i++) {
        max_price = max(prices[i], max_price);
        answer = max(answer, max_price - price[i]);
    }
    return answer;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> prices(n);
        for (int &x : prices) {
            cin >> x;
        }
        vector<long long> res = windowDrawdown(prices, k);
        for (size_t i = 0; i < res.size(); i++) {
            cout << (i ? " " : "") << res[i];
        }
        cout << "\n";
    }
}
#endif
