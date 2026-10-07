#include <bits/stdc++.h>
using namespace std;
#define 
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    vector<int> coins(n);
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }
    int total = accumulate(coins.begin(), coins.end(), 0);
    vector<bool> dp(total + 1, false);
    dp[0] = true;
    for (int coin : coins) {
        for (int i = total; i >= coin; i--) {
            dp[i] = dp[i] || dp[i - coin];
        }
    }

    int count = 0;
    for (int i = 1; i <= total; i++) {
        if (dp[i]) {
            count += 1;
        }
    }

    cout << count << "\n";
    for (int i = 1; i <= total; i++) {
        if (dp[i]) {
            cout << i << " ";
        }
    }
    cout << "\n";
    return 0;
}