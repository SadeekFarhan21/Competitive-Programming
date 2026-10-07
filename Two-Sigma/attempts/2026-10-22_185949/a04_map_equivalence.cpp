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

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

vector<vector<int>> label_regions(vector<vector<int>> &grid, int region_count) {
    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<int>> regions(rows, vector<int>(cols, -1));
    region_count = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (grid[i][j] != || region[i][j] != -1) {
                continue;
            }

            int id = region_count + 1;
            vector<pair<int, int>> stack = {{i, j}};
            while (!stack.empty()) {
                auto [x, y] = stack.back();
                stack.pop_back();
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];
                    if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && grid[nx][ny] == 1 && region[nx][ny] == -1) {
                        region[nx][ny] = id;
                        stack.push_back({nx, ny});
                    }
                }
            }
        }
    }
    return region;
}

int countMatchingRegions(const vector<vector<int>> &a, const vector<vector<int>> &b) {
    // your code here
    int regions_a, regions_b;
    auto region_a = label_regions(a, regions_a);
    auto region_b = label_regions(b, regions_b);

    int rows = a.size();
    int cols = a[0].size();
    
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
        for (auto *g : {&a, &b}) {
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
