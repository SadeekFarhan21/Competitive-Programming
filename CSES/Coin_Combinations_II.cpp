#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, x;
    cin >> n >> x;
    vector<int> coins(n);
    vector<int> dp(x + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }
    dp[0] = 1;
    for (int c : coins) {
        for (int i = c; i <= x; i++) {
            dp[i] = (dp[i] % MOD + dp[i - c] % MOD) % MOD;
        }
    }
    cout << dp[x] << '\n';
    return 0;
}

// just changed the order that's it
