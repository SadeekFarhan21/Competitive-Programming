#include <bits/stdc++.h>
using namespace std;
#define int long long

struct DSU {
    vector<int> parent;
    vector<int> size;
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int find(int a) {
        if (a == parent[a]) {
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

struct Edge {
    long long w;
    int u, v, id;

    bool operator<(const Edge &other) const {
        return w > other.w;
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long s;
    cin >> n >> m >> s;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i + 1;
    }

    sort(edges.begin(), edges.end());

    DSU dsu(n);
    vector<int> deleted_edges;
    vector<Edge> candidate_removals;

    for (int i = 0; i < m; i++) {
        if (dsu.unite(edges[i].u, edges[i].v)) {
        } else {
            candidate_removals.push_back(edges[i]);
        }
    }

    sort(candidate_removals.begin(), candidate_removals.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    long long current_cost = 0;
    for (const auto &edge : candidate_removals) {
        if (current_cost + edge.w <= s) {
            current_cost += edge.w;
            deleted_edges.push_back(edge.id);
        } else {
            break;
        }
    }

    cout << deleted_edges.size() << '\n';
    for (int i = 0; i < deleted_edges.size(); i++) {
        cout << deleted_edges[i] << " ";
    }
    cout << '\n';
    return 0;
}