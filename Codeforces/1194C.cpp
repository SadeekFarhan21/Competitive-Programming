#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    string s, t, p;
    cin >> s >> t >> p;
    int j = 0;
    for (int i = 0; i < t.size(); i++) {
        if (j < s.size() && t[i] == s[j]) {
            j++;
        }
    }

    if (j != s.size()) {
        cout << "NO\n";
        return;
    }
    
    map<char, int> needed;
    for (char c : t) {
        needed[c] += 1;
    }
    for (char c : s) {
        needed[c] -= 1;
    }

    for (auto x : needed) {
        if (x.second < 0) {
            cout << "NO\n";
            return;
        }
    }

    map<char, int> available;
    for (char c : p) {
        available[c] += 1;
    }
    for (auto x : needed) {
        if (x.second > available[x.first]) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    return;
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