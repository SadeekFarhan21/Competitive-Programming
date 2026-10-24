#include <bits/stdc++.h>
using namespace std;

int palindrome(int n) {
    int h1 = (n / 60) / 10;
    int h2 = (n / 60) % 10;
    int m1 = (n % 60) / 10;
    int m2 = (n % 60) % 10;
    return (h1 == m2 && h2 == m1);
}

void solve() {
    string s;
    cin >> s;
    stringstream ss(s);
    int diff;
    cin >> diff;
    int hours = 0;
    int minutes = 0;
    char colon;
    int count = 0;
    ss >> hours >> colon >> minutes;
    int time = hours * 60 + minutes;
    vector<bool> visited(1440);
    while (!visited[time]) {
        visited[time] = true;
        if (palindrome(time)) {
            count += 1;
        }
        time += diff;
        time %= 1440;
    }
    cout << count << "\n";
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