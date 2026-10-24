#include <bits/stdc++.h>
using namespace std;
#define int long long

int difference(string &a, string &b) {
    if (a.size() != b.size()) {
        return -1;
    }
    int count = 0;
    for (int i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) {
            count += 1;
        }
    }
    return count;
}

bool is_valid(vector<int> &a, string b) {
    int count = 0;
    for (int i = 0; i < a.size(); i++){
        int diff = difference(a[i], b);
        if(diff != -1 && diff == 1){
            count += 1;
        }
    }
    if(count >= 2){
        return false;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<string> a(n), b(m);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }
    map<string, int> mp;
    for (int i = 0; i < n; i++) {
        if (exists(a[i], b)) {
            mp[a[i]] += 1;
        } else {
            
        }
    }

    for (auto x : mp) {
        cout << x.second << "\n";
    }
    return 0;
}