#include <bits/stdc++.h>
using namespace std;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    char a, b, c, d;
    cin >> a >> b >> c >> d;
    if ((a == 'A' && (b == 'D' || c == 'D')) ||
        (b == 'A' && (a == 'D' || d == 'D')) ||
        (c == 'A' && (a == 'D' || d == 'D')) ||
        (d == 'A' && (b == 'D' || c == 'D'))) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}