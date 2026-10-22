#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
#define int long long
#define double long double

void solve() {
    int n;
    cin >> n;
    vector<int> v(n + 1);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        v[x] = i;
    }

    if (v[n] < min(v[1], v[2])) {
        cout << v[n] << ' ' << min(v[1], v[2]) << '\n';
    } else if (v[n] > max(v[1], v[2])) {
        cout << v[n] << ' ' << max(v[1], v[2]) << '\n';
    } else {
        cout << v[1] << ' ' << v[2] << '\n';
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        solve();
    }
}