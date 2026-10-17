#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }
    // best[i][j] = true if (i, j) can be reached with the smallest prefix so far
    vector<vector<bool>> best(n, vector<bool>(n, false));
    best[0][0] = true;
    string ans(1, grid[0][0]);
    for (int d = 1; d <= 2 * (n - 1); d++) {
        int lo = max(0LL, d - (n - 1));
        int hi = min(d, n - 1);
        char mn = 'Z' + 1;
        for (int i = lo; i <= hi; i++) {
            int j = d - i;
            if ((i > 0 && best[i - 1][j]) || (j > 0 && best[i][j - 1])) {
                mn = min(mn, grid[i][j]);
            }
        }
        for (int i = lo; i <= hi; i++) {
            int j = d - i;
            if ((i > 0 && best[i - 1][j]) || (j > 0 && best[i][j - 1])) {
                if (grid[i][j] == mn) {
                    best[i][j] = true;
                }
            }
        }
        ans += mn;
    }
    cout << ans << '\n';
    return 0;
}
