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
    int n, m, k;
    cin >> n >> m >> k;
    vector<double> plots(n), circles(m), squares(k), areas;
    for (int i = 0; i < n; i++) {
        cin >> plots[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> circles[i];
        areas.push_back(circles[i]);
    }
    for (int i = 0; i < k; i++) {
        cin >> squares[i];
        areas.push_back(squares[i] / sqrt(2));
    }
    sort(areas.begin(), areas.end());
    sort(plots.begin(), plots.end());
    queue<double> x(areas.begin(), areas.end());
    queue<double> y(plots.begin(), plots.end());
    int count = 0;
    while (!x.empty() && !y.empty()) {
        double item = x.front();
        double plot = y.front();
        if (item < plot) {
            x.pop();
            y.pop();
            count += 1;
        } else {
            y.pop();
        }
    }
    cout << count << '\n';
}