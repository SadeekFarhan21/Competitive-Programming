// Reference solution for A04 (Map Equivalence / Image Matching). Spoilers.
//
// Key ideas:
//   1. Flood fill each grid and give every land cell the id of its region (-1 for water).
//      Use an explicit stack, not recursion: a 700x700 region would overflow the stack.
//   2. Region r of grid A matches iff
//        - every cell of r lies in the SAME region s of grid B, and
//        - r and s have the same size (so s has no extra cells outside r).
//   3. One pass over the grid records, for each A-region, which B-region it maps to
//      (or "mixed" if it touches water or two B-regions), plus both region sizes.
//
// Complexity: O(n * m) time and space.
#include <bits/stdc++.h>
using namespace std;

// Returns a grid of region ids (-1 for 0 cells) and sets regionCount.
static vector<vector<int>> labelRegions(const vector<vector<int>>& grid, int& regionCount) {
    int rows = grid.size();
    int cols = rows > 0 ? grid[0].size() : 0;
    vector<vector<int>> region(rows, vector<int>(cols, -1));
    regionCount = 0;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] != 1 || region[i][j] != -1) continue;  // water or already labelled

            // iterative DFS from (i, j)
            int id = regionCount++;
            vector<pair<int, int>> stack = {{i, j}};
            region[i][j] = id;
            while (!stack.empty()) {
                auto [r, c] = stack.back();
                stack.pop_back();
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    bool inside = nr >= 0 && nr < rows && nc >= 0 && nc < cols;
                    if (inside && grid[nr][nc] == 1 && region[nr][nc] == -1) {
                        region[nr][nc] = id;  // label when pushing so nothing is pushed twice
                        stack.push_back({nr, nc});
                    }
                }
            }
        }
    }
    return region;
}

int countMatchingRegions(const vector<vector<int>>& a, const vector<vector<int>>& b) {
    int regionsA, regionsB;
    auto regionA = labelRegions(a, regionsA);
    auto regionB = labelRegions(b, regionsB);

    int rows = a.size();
    int cols = rows > 0 ? a[0].size() : 0;

    const int UNSET = -2, MIXED = -1;
    vector<int> partner(regionsA, UNSET);  // the B region that A-region r sits in, or MIXED
    vector<int> sizeA(regionsA, 0), sizeB(regionsB, 0);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (regionB[i][j] >= 0) sizeB[regionB[i][j]]++;

            int r = regionA[i][j];
            if (r < 0) continue;  // water in A
            sizeA[r]++;

            // regionB[i][j] is -1 (water in B) or a B region id
            if (partner[r] == UNSET) {
                partner[r] = regionB[i][j];
            } else if (partner[r] != regionB[i][j]) {
                partner[r] = MIXED;
            }
        }
    }

    int matches = 0;
    for (int r = 0; r < regionsA; r++) {
        int s = partner[r];
        if (s >= 0 && sizeB[s] == sizeA[r]) {
            matches++;
        }
    }
    return matches;
}
