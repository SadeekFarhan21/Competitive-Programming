// A02. Exchange Rate (best conversion)
//
// Given an asymmetric currency rate table, compute the best rate from source to
// destination. A path may not revisit a currency (simple paths only, no cycles).
//
// Rules the tests assume:
//   - rate[i][j] > 0 means i -> j is possible at that rate; <= 0 means unavailable.
//   - Maximize the product over simple paths (no repeated currency).
//   - src == dst -> 1.0. Unknown name or unreachable -> -1.0.
//   - n <= 10.
//
// Input:  T, then T test cases, each: n, then n currency names, then n lines of
//         n reals (rate[i][j]), then src and dst names.
// Output: one line per test case with the best rate, 6 decimal places.
// Constraints: 1 <= n <= 10, rates in [0, 10], src/dst may be names not in the table.
#include <bits/stdc++.h>
using namespace std;

double bestRate(const vector<string> &names, const vector<vector<double>> &rate, const string &src, const string &dst) {
    
    // your code here
    return 0.0;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    cout << fixed << setprecision(6);
    while (t--) {
        int n;
        cin >> n;
        vector<string> names(n);
        for (auto &s : names) {
            cin >> s;
        }
        vector<vector<double>> rate(n, vector<double>(n));
        for (auto &row : rate) {
            for (double &x : row) {
                cin >> x;
            }
        }
        string src, dst;
        cin >> src >> dst;
        cout << bestRate(names, rate, src, dst) << "\n";
    }
}
#endif
