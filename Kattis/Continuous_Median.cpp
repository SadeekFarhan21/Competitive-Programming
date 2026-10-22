#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <queue>

using namespace std;
using namespace __gnu_pbds;
#define int long long
#define double long double

void solve() {
    int n;
    cin >> n;
    priority_queue<int> left;
    priority_queue<int, vector<int>, greater<int>> right;
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        if (left.empty() || a <= left.top()) {
            left.push(a);
        } else {
            right.push(a);
        }

        if (left.size() > right.size() + 1) {
            right.push(left.top());
            left.pop();
        }
        else if (right.size() > left.size()) {
            left.push(right.top());
            right.pop();
        }
        if (i % 2 == 0) {
            sum += (left.top() + right.top()) / 2.0;
        } else {
            sum += left.top();
        }
    }
    cout << sum << '\n';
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
    return 0;
}