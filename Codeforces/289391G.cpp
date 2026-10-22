#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> size;
    vector<int> parent;

    DSU(int n) {
        size.resize(n + 1, 1);
        parent.resize(n + 1);
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
    }
    int find(int a) {
        if (parent[a] == a) {
            return a;
        }
        return parent[a] = find(parent[a]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }

        if (size[a] < size[b]) {
            swap(a, b);
        }
        size[a] += size[b];
        parent[b] = a;
        return true;
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;
    int answer = INT_MIN;
    DSU dsu(n);
    vector<pair<int, pair<int, int>>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i].first = w;
        edges[i].second.first = u;
        edges[i].second.second = v;
    }

    sort(edges.begin(), edges.end());
    for (auto edge : edges) {
        int w = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;
        if (dsu.unite(u, v)) {
            answer = max(answer, w);
        }
    }
    cout << answer << '\n';
}