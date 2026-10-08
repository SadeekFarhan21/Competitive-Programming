#include <bits/stdc++.h>
using namespace std;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int a, b;
    cin >> a >> b;
    int total = a + b;
    int count = 0;
    while (total != 0) {
        total /= 10;
        count += 1;
    }
    cout << count << "\n";
}