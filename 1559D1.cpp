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
    int n, m1, m2;
    cin >> n >> m1 >> m2;

    DSU mocha(n + 1), diana(n + 1);
    for (int i = 0; i < m1; i++) {
        int a, b;
        cin >> a >> b;
        mocha.unite(a, b);
    }
    for (int i = 0; i < m2; i++) {
        int a, b;
        cin >> a >> b;
        diana.unite(a, b);
    }

    vector<pair<int, int>> edges;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (mocha.find(i) != mocha.find(j) && diana.find(i) != diana.find(j)) {
                mocha.unite(i, j);
                diana.unite(i, j);
                edges.push_back({i, j});
            }
        }
    }
    cout << edges.size() << "\n";
    for (auto a : edges) {
        cout << a.first << ' ' << a.second << '\n';
    }
    return 0;
}