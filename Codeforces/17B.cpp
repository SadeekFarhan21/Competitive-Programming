#include <bits/stdc++.h>
using namespace std;
#define int long long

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
            swap(a, b);
        }

        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    DSU dsu(n + 1);
    vector<int> v(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }
    int m;
    cin >> m;
    vector<pair<int, pair<int, int>>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i].first = w;
        edges[i].second.first = u;
        edges[i].second.second = v;
    }
    int answer = 0;
    sort(edges.begin(), edges.end());
    for (auto x : edges) {
        int w = x.first;
        int a = x.second.first;
        int b = x.second.second;
        if (v[a] > v[b] && dsu.unite(a, b)) {
            answer += w;
        } else if (v[a] < v[b]) {
            answer += w;
        }
    }

    for (int i = 1; i < n; i++) {
        if (dsu.unite(i, i + 1)) {
            cout << -1 << '\n';
            return 0;
        }
    }
    cout << answer << '\n';
    return 0;
}