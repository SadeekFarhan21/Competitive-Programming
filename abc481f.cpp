#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9 + 1;
const int MOD = 998244353;
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> distance(n + 1, INF);
    int source = 1;
    distance[source] = 0;
    pq.emplace(0, source);
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        adj[a].push_back({b, w});
    }

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();
        if (d > distance[node]) {
            continue;
        }

        for (auto [neighbor, weight] : adj[node]) {
            int new_distance = (distance[node] * 10 + weight) % MOD;
            int current_distance = distance[neighbor] % MOD;
            if (current_distance > new_distance) {
                distance[neighbor] = new_distance;
                pq.emplace(distance[neighbor], neighbor);
            }
        }
    }
    for (int i = 2; i <= n; i++) {
        cout << distance[i] << '\n';
    }
}