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

void backtracking(int current, int target, double rate_so_far, double &best, const vector<vector<double>> &rate, vector<bool> &visited) {
    if (current == target) {
        if (rate_so_far > best) {
            best = rate_so_far;
        }
        return;
    }

    for (int next = 0; next < rate.size(); next += 1) {
        if (!visited[next] && rate[current][next] > 0) {
            visited[next] = true;
            backtracking(next, target, rate_so_far * rate[current][next], best, rate, visited);
            visited[next] = false;
        }
    }
}

double bestRate(const vector<string> &names, const vector<vector<double>> &rate, const string &src, const string &dst) {
    int from = -1, to = -1;
    for (int i = 0; i < names.size(); i++) {
        if (names[i] == src) {
            from = i;
        }
        if (names[i] == dst) {
            to = i;
        }
    }

    if (from == -1 || to == -1) {
        return -1;
    }
    if (from == to) {
        return 1;
    }
    vector<bool> visited(names.size(), false);
    visited[from] = true;
    double best = -1;
    backtracking(from, to, 1, best, rate, visited);
    return best;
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
