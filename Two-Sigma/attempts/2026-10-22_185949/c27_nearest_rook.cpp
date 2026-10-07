// C27. Nearest Rook
//
// Given x[], y[] and names[] for n points on a plane, for each queried name
// return the name of the nearest other point that shares the same x or the
// same y as the queried point, or "NONE" if there is no such point.
//
// Rules:
//   - Distance is Manhattan distance.
//   - The query point itself never counts.
//   - Ties go to the lexicographically smallest name.
//   - Names are unique, and every query is one of the names. Another point at
//     the same coordinate is at distance 0 and counts.
//
// Input:  T, then T test cases, each:
//           n, then n lines "name x y",
//           q, then q names.
// Output: for each test case, q lines with the answers.
// Constraints: 1 <= n <= 1e5, 1 <= q <= 2e4, |x|, |y| <= 1e9, sums over all
//              test cases also <= 1e5; names are lowercase letters/digits.
#include <bits/stdc++.h>
using namespace std;

vector<string> nearestRook(const vector<int>& x, const vector<int>& y,
                           const vector<string>& names, const vector<string>& queries) {
    // your code here
    return {};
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
        vector<int> x(n), y(n);
        vector<string> names(n);
        for (int i = 0; i < n; i++) {
            cin >> names[i] >> x[i] >> y[i];
        }
        int q;
        cin >> q;
        vector<string> queries(q);
        for (auto& s : queries) {
            cin >> s;
        }
        for (const auto& r : nearestRook(x, y, names, queries)) {
            cout << r << "\n";
        }
    }
}
#endif
