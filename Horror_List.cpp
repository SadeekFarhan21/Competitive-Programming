#include <bits/stdc++.h>
#include <climits>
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
    int n, h, l;
    cin >> n >> h >> l;
    vector<int> distance(n, LLONG_MAX);
    vector<vector<int>> adj(n);
    queue<int> q;
    for (int i = 0; i < h; i++) {
        int a;
        cin >> a;
        distance[a] = 0;
        q.push(a);
    }
    for (int i = 0; i < l; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        for (int neighbor : adj[node]) {
            if (distance[neighbor] == LLONG_MAX) {
                distance[neighbor] = distance[node] + 1;
                q.push(neighbor);
            }
        }
    }
    int answer = 0;
    for (int i = 1; i < n; i++) {
        if (distance[i] > distance[answer]) {
            answer = i;
        }
    }

    cout << answer << '\n';
    return 0;
}