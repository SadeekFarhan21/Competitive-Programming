#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, x;
    cin >> n >> x;
    vector<int> dp(x + 1, INT_MAX);
    vector<int> coins(n);
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
        dp[coins[i]] = 1;
    }
    dp[0] = 0;
    for (int c : coins) {
        for (int i = x; i >= 0; i--) {
            if (i - c >= 0) {
                dp[i] = min(dp[i], 1 + dp[i - c]);
            }
        }
    }
    cout << dp[x] << "\n";
    return 0;
}

// 10 minutes
// definitely dp[coins[i]] = 1 was the key because that initializes the whole thing to be 1