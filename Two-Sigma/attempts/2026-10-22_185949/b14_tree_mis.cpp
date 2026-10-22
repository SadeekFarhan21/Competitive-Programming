// B14. Maximum Independent Set on a Tree (pairwise strangers)
//
// n people, numbered 0..n-1, and n-1 pairs (u, v) of people who know each other.
// The graph is guaranteed to be a tree. Return the largest number of people you can
// select such that no two selected people know each other.
//
// Example: n = 5, edges = [(0,1), (0,2), (1,3), (1,4)] -> 3   (pick 2, 3, 4)
//
// Rules the tests assume:
//   - The edges form one connected tree (no cycles, no duplicates, no self-loops).
//   - n = 1 -> 1 (one person, no edges).
//   - The tree can be a path of 1e5 people. Deep recursion may overflow the stack, so
//     prefer an iterative DFS/BFS.
//
// Follow-up (talk, don't code): without the tree guarantee the problem is NP-hard.
// For small graphs use bitmask search (see A10); for bipartite graphs,
// MIS = n - maximum matching (Konig's theorem).
//
// Input:  T, then T test cases, each: n, then n-1 lines "u v".
// Output: one line per test case with the answer.
// Constraints: 1 <= n <= 1e5, sum of n <= 2e5.
#include <bits/stdc++.h>
using namespace std;

int maxIndependentSet(int n, const vector<pair<int, int>>& edges) {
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
        vector<pair<int, int>> edges(n - 1);
        for (auto& [u, v] : edges) {
            cin >> u >> v;
        }
        cout << maxIndependentSet(n, edges) << "\n";
    }
}
#endif
