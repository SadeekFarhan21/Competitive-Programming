#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    vector<string> grid(n);
    vector<vector<int>> dp(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }

    bool obstacle_found = false;
    for (int i = 0; i < n; i++) {
        if (grid[i][0] == '*') {
            obstacle_found = true;
        }
        dp[i][0] = !obstacle_found;
    }

    obstacle_found = false;
    for (int i = 0; i < n; i++) {
        if (grid[0][i] == '*') {
            obstacle_found = true;
        }
        dp[0][i] = !obstacle_found;
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            if (grid[i][j] != '*') {
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
                while (dp[i][j] >= MOD)
                    dp[i][j] -= MOD;
            } else {
                dp[i][j] = 0;
            }
        }
    }
    cout << dp[n - 1][n - 1] << "\n";
    return 0;
}