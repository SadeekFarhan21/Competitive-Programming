// A04. Map Equivalence (matching land regions, a.k.a. Image Matching)
//
// Two same-size 0/1 grids. Count connected regions of 1s whose shape and
// relative position are identical in both grids.
//
// Rules the tests assume:
//   - 4-directional connectivity (up/down/left/right, not diagonal).
//   - A region matches when the exact same set of cells is a full region in
//     both grids (a region of A that is only part of a bigger region in B,
//     or vice versa, does not match).
//   - Grids may be empty or have 0 columns -> 0.
//
// Input:  T, then T test cases, each: n m, then n rows of grid A, then n rows of
//         grid B; each row is a string of m characters '0'/'1'.
// Output: one line per test case with the count.
// Constraints: 1 <= n, m <= 700, sum of n * m <= 5e5.
#include <bits/stdc++.h>
using namespace std;

int countMatchingRegions(const vector<vector<int>>& a, const vector<vector<int>>& b) {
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
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(n, vector<int>(m)), b(n, vector<int>(m));
        for (auto* g : {&a, &b}) {
            for (int i = 0; i < n; i++) {
                string row;
                cin >> row;
                for (int j = 0; j < m; j++) {
                    (*g)[i][j] = row[j] - '0';
                }
            }
        }
        cout << countMatchingRegions(a, b) << "\n";
    }
}
#endif
