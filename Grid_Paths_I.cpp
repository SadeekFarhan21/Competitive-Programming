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
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '*') {
                dp[i][j] = 0;
            }
        }
    }
    bool obstacleFound = false;
    for (int i = 0; i < n; i++) {
        if (grid[i][0] == '*') {
            obstacleFound = true;
        }

        if (obstacleFound) {
            dp[i][0] = 0;
        } else {
            dp[i][0] = 1;
        }
    }

    obstacleFound = false;
    for (int i = 0; i < n; i++) {
        if (grid[0][i] == '*') {
            obstacleFound = true;
        }

        if (obstacleFound) {
            dp[0][i] = 0;
        } else {
            dp[0][i] = 1;
        }
    }
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            if (grid[i][j] != '*') {
                dp[i][j] = (dp[i - 1][j] % MOD + dp[i][j - 1] % MOD) % MOD;
            }
        }
    }
    cout << dp[n - 1][n - 1] << '\n';
    return 0;
}