#include <bits/stdc++.h>
using namespace std;
#define int long long
void dfs(int node, vector<bool> &visited, vector<vector<int>> &adj, vector<int> &component, int &edges) {
    visited[node] = true;
    component.push_back(node);
    for (auto neighbor : adj[node]) {
        edges += 1;
        if (!visited[neighbor]) {
            dfs(neighbor, visited, adj, component, edges);
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1, vector<int>());
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<bool> visited(n + 1, false);
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            vector<int> component;
            int count = 0;
            dfs(i, visited, adj, component, count);
            int expected = (component.size()) * (component.size() - 1) / 2;
            count /= 2;
            if (expected != count) {
                cout << "NO\n";
                return 0;
            }
        }
    }

    cout << "YES\n";
    return 0;
}
