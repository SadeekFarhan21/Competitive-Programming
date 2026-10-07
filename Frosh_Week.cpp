#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
#define int long long
#define double long double

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    queue<int> x, y;
    for (int i = 0; i < n; i++) {
        x.push(a[i]);
    }
    for (int i = 0; i < m; i++) {
        y.push(b[i]);
    }
    int count = 0;
    while (!y.empty()) {
        if (y.front() >= x.front()) {
            y.pop(); x.pop(); count += 1;
        } else {
            y.pop();
        }
    }
    cout<< count << '\n';
}