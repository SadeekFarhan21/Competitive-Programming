#include <bits/stdc++.h>
using namespace std;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    map<string, int> m;
    int index = 1;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        if (m.find(s) == m.end()) {
            m[s] = index;
            cout << index << '\n';
            index += 1;
        } else {
            cout << m[s] << '\n';
        }
    }
    return 0;
}