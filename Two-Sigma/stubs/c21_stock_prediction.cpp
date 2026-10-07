// C21. Stock Prediction Game (nearest smaller day)
//
// prices[i] is the price on day i+1. For a queried day, return the nearest day
// whose price is strictly smaller than the queried day's price.
//
// Rules:
//   - Days are 1-indexed.
//   - If two days are equally near, return the smaller day number.
//   - Return -1 if there is no such day, or if the queried day is out of range.
//   - predictAnswers returns one answer per query, in order.
//
// Input:  T, then T test cases, each: n, then n prices, then q, then q days.
// Output: for each test case, one line with the q answers separated by spaces.
// Constraints: 1 <= n <= 2e5, 1 <= q <= 1e5, sums over all test cases
//              <= 4e5, 0 <= price <= 1e9.
#include <bits/stdc++.h>
using namespace std;

vector<int> predictAnswers(const vector<int>& prices, const vector<int>& queries) {
    // your code here
    return {};
}

int predictAnswer(const vector<int>& prices, int day) {
    // your code here
    return -1;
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
        for (int& p : prices) {
            cin >> p;
        }
        int q;
        cin >> q;
        vector<int> days(q);
        for (int& d : days) {
            cin >> d;
        }
        vector<int> ans = predictAnswers(prices, days);
        for (int i = 0; i < (int)ans.size(); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << ans[i];
        }
        cout << "\n";
    }
}
#endif
