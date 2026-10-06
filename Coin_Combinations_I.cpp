#include <bits/stdc++.h>
using namespace std;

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
        dp[coins[i]] = 1;
    }

    for (int i = 0; i <= x; i++) {
        for (int c : coins) {
            if (i - c >= 0)
                dp[i] += dp[i - c];
        }
    }
    cout << dp[x] << '\n';
    return 0;
}

// traversing through capacity not the other way around
// 15 mins