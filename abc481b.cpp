#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, k;
    cin >> n >> k;
    vector<int> v(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }
    int count = v[0] == k;
    for (int i = 1; i <= n; i++) {
        if ((v[i] > k && v[i - 1] < k) || (v[i] < k && v[i - 1] > k)) {
            count += 1;
        }

    }
    for (int i = 1; i <= n; i++) {
        if (v[i] == k) {
            count += 1;
        }
    }
    cout << count << '\n';
    return 0;
}