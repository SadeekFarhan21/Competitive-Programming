#include <bits/stdc++.h>
using namespace std;
#define ll long long
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, q;
    cin >> n >> q;
    vector<ll> v(2 * n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
        v[i + n] = v[i];
    }

    vector<ll> prefix(2 * n + 1);
    prefix[0] = 0;
    for (int i = 1; i <= 2 * n; i++) {
        prefix[i] = prefix[i - 1] + v[i - 1];
    }

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        cout << prefix[b] - prefix[a - 1] << "\n";
    }

    return 0;
}