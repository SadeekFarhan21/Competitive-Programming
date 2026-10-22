// C29. Linear Interpolator
//
// You are given n known points (x, y) sorted by strictly increasing x, and q
// query x-coordinates. Return the linearly interpolated y-value for every query.
// For a query x between adjacent points (x1, y1) and (x2, y2):
//     y = y1 + (x - x1) * (y2 - y1) / (x2 - x1)
//
// Rules:
//   - A query that exactly matches a known x returns that point's y.
//   - Every query lies in [x1, xn]; queries are NOT sorted.
//   - interpolate returns one value per query, in order. The driver prints
//     each with 6 decimals, and prints 0.000000 instead of -0.000000.
//
// Input:  n, then n lines "x y", then q, then q query x-coordinates.
// Output: one line with the q interpolated values separated by spaces.
// Constraints: 2 <= n <= 2e5, 1 <= q <= 2e5, x1 < x2 < ... < xn,
//              x and y are signed 32-bit integers.
#include <bits/stdc++.h>
using namespace std;

vector<double> interpolate(const vector<int>& xs, const vector<int>& ys, const vector<int>& queries) {
    // your code here
    return {};
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> xs(n), ys(n);
    for (int i = 0; i < n; i++) {
        cin >> xs[i] >> ys[i];
    }
    int q;
    cin >> q;
    vector<int> queries(q);
    for (int& x : queries) {
        cin >> x;
    }
    vector<double> ans = interpolate(xs, ys, queries);
    cout << fixed << setprecision(6);
    for (int i = 0; i < (int)ans.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        double v = ans[i];
        if (v > -5e-7 && v < 5e-7) {
            v = 0.0;  // never print -0.000000
        }
        cout << v;
    }
    cout << "\n";
}
#endif
