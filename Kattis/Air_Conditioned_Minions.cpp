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
    int n;
    cin >> n;
    vector<pair<int, int>> intervals(n);
    for (int i = 0; i < n; i++) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    sort(intervals.begin(), intervals.end());
    stack<pair<int, int>> answer;
    answer.push(intervals[0]);
    for (int i = 1; i < n; i++) {
        auto previous = answer.top();
        auto current = intervals[i];
        if (current.first <= previous.second) {
            answer.top().second = max(previous.second, current.second);
        } else {
            answer.push(current);
        }
    }
    cout << answer.size() << '\n';
    return 0;
}