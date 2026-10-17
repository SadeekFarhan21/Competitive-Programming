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
    vector<int> v(n + 7);
    v[0] = 0;
    v[1] = 1;
    v[2] = v[1] + 1;
    v[3] = v[1] + v[2] + 1;
    v[4] = v[1] + v[2] + v[3] + 1;
    v[5] = v[1] + v[2] + v[3] + v[4] + 1;
    v[6] = v[1] + v[2] + v[3] + v[4] + v[5] + 1;
    for (int i = 7; i < n + 7; i++) {
        v[i] = ((v[i - 1] % MOD) + (v[i - 2] % MOD) + (v[i - 3] % MOD) + (v[i - 4] % MOD) + (v[i - 5] % MOD) + (v[i - 6] % MOD)) % MOD;
    }
    cout << v[n] << '\n';
    return 0;
}

// 3 minutes