// Reference solution for A02 (Exchange Rate). Spoilers.
//
// Key ideas:
//   1. Currencies are nodes, rates are directed edges; a conversion path multiplies rates.
//   2. Only simple paths are allowed (no currency twice) and n <= 10, so try them all with
//      DFS + backtracking: mark visited on the way in, unmark on the way out.
//   3. Check the special cases first: unknown name -> -1, src == dst -> 1.0.
//   Why not Dijkstra / Bellman-Ford: a cycle with product > 1 is arbitrage, so without
//   the "simple path" rule the best rate is unbounded, and greedy shortest-path logic
//   doesn't apply to maximising products over simple paths.
//
// Complexity: O(n!) paths in the worst case, fine for n <= 10. O(n) recursion depth.
#include <bits/stdc++.h>
using namespace std;

static void searchPaths(int current, int target, double rateSoFar,
                        const vector<vector<double>> &rate, vector<bool> &visited, double &best) {
    if (current == target) {
        best = max(best, rateSoFar);
        return;
    }
    int n = rate.size();
    for (int next = 0; next < n; next++) {
        bool canConvert = rate[current][next] > 0; // <= 0 means "no rate available"
        if (!visited[next] && canConvert) {
            visited[next] = true;
            searchPaths(next, target, rateSoFar * rate[current][next], rate, visited, best);
            visited[next] = false; // backtrack so other paths may use this currency
        }
    }
}

double bestRate(const vector<string> &names, const vector<vector<double>> &rate, const string &src, const string &dst) {
    int from = -1, to = -1;
    for (int i = 0; i < (int)names.size(); i++) {
        if (names[i] == src)
            from = i;
        if (names[i] == dst)
            to = i;
    }
    if (from == -1 || to == -1) {
        return -1.0;
    }
    if (from == to) {
        return 1.0;
    }

    vector<bool> visited(names.size(), false);
    visited[from] = true;
    double best = -1.0; // stays -1 if dst is unreachable
    searchPaths(from, to, 1.0, rate, visited, best);
    return best;
}
