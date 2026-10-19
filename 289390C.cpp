#include <bits/stdc++.h>
using namespace std;
#define int long long

struct DSU {
    vector<int> size, parent, value;
    DSU(int n) {
        size.resize(n + 1);
        parent.resize(n + 1);
        value.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            size[i] = 1;
            parent[i] = i;
            value[i] = 0;
        }
    }

    int find(int a) {
        if (a == parent[a]) {
            return a;
        }
        int p = parent[a];
        int root = find(p);
        value[a] += value[p];
        parent[a] = root;
        return root;
    }

    void add(int a, int b) {
        int root = find(a);
        value[root] += b;
    }

    int get(int a) {
        find(a);
        return value[a];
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
        value[b] -= value[a];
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
    DSU graph(n + 1);
    for (int i = 0; i < m; i++) {
        string x;
        cin >> x;
        if (x == "add") {
            int a, b;
            cin >> a >> b;
            graph.add(a, b);
        } else if (x == "join") {
            int a, b;
            cin >> a >> b;
            graph.unite(a, b);
        } else {
            int a;
            cin >> a;
            cout << graph.get(a) << "\n";
        }
    }
    return 0;
}