#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int i = n - 1;
    while (i > 0 && a[i - 1] >= a[i]) {
        i--;
    }
    while (i > 0 && a[i - 1] <= a[i]) {
        i--;
    }
    cout << i << '\n';
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    while (n--) {
        solve();
    }
    return 0;
}