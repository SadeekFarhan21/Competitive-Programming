#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    vector<int> size;

    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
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
            swap(size[a], size[b]);
        }
        size[a] += size[b];
        parent[b] = a;
        return true;
    }
};

void solve(int a, int b) {
    DSU dsu(a);
    vector<pair<int, pair<int, int>>> edges(b);
    int total = 0;
    for (int i = 0; i < b; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i].first = w;
        edges[i].second.first = u;
        edges[i].second.second = v;
        total += w;
    }

    sort(edges.begin(), edges.end());
    int answer = 0;
    for (auto x : edges) {
        int w = x.first;
        int u = x.second.first;
        int v = x.second.second;
        if (dsu.unite(u, v)) {
            answer += w;
        }
    }
    cout << total - answer << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int a, b;
    while (cin >> a >> b && (a != 0 && b != 0)) {
        solve(a, b);
    }
    return 0;
}