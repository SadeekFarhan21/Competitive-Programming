#include <bits/stdc++.h>
using namespace std;
int INF = 1e9 + 7;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<vector<int>> adj(n + 1, vector<int>());
    vector<int> distance(n + 1, INF);
    vector<int> minimum(n + 1, INF);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        minimum[a] = min(minimum[a], b);
    }

    int start = s;
    int end = t;
    deque<int> q;
    q.push_back(start);
    distance[start] = 0;
    while (!q.empty()) {
        int node = q.front();
        q.pop_front();
        for (int neighbor : adj[node]) {
            if (neighbor != minimum[node]) {
                if (distance[node] + 1 < distance[neighbor]) {
                    q.push_back(neighbor);
                    distance[neighbor] = distance[node] + 1;
                }
            } else {
                if (distance[node] < distance[neighbor]) {
                    distance[neighbor] = distance[node];
                    q.push_front(neighbor);
                }
            }
        }
    }

    if (distance[end] == INF) {
        cout << -1 << '\n';
    } else {
        cout << distance[end] << '\n';
    }
    return 0;
}